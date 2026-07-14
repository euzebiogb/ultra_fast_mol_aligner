#include <iostream>
#include <vector>
#include <string>
#include <omp.h>
#include <Eigen/Dense>
#include <memory>

#include "math/Transform.h"
#include "utils/CLI.h"
#include "io/SDFParser.h"
#include "io/Mol2Parser.h"
#include "io/MolWriter.h"
#include "io/CSVWriter.h"
#include "core/Molecule.h"
#include "algorithm/Conformational.h"
#include "algorithm/HeuristicSearch.h"
#include "algorithm/VolumeOptimizer.h"
#include "algorithm/SmilesGenerator.h"

#include <filesystem>
#include <queue>
#include <algorithm>

struct Hit {
    Molecule mol;
    AlignmentResult res;
    // Para Min-Heap: o topo da fila será o que tem MENOR score dentro do Top N
    bool operator<(const Hit& other) const {
        return res.combinedScore > other.res.combinedScore; 
    }
};

int main(int argc, char** argv) {
    CLI::Options opts = CLI::parseArgs(argc, argv);
    if (!opts.isValid) {
        CLI::printHelp();
        return EXIT_FAILURE;
    }

    std::cout << "[INFO] Inicializando Super Aligner...\n";

    Molecule refMol = Mol2Parser::load(opts.refMolPath);
    std::cout << "[INFO] Referencia carregada: " << refMol.numAtoms() << " atomos.\n";
    if (refMol.numAtoms() == 0) return EXIT_FAILURE;

    std::ifstream sdfFile(opts.queryLibraryPath);
    if (!sdfFile.is_open()) {
        std::cerr << "[Error] Nao foi possivel abrir biblioteca SDF: " << opts.queryLibraryPath << std::endl;
        return EXIT_FAILURE;
    }

    // Optional SDF writer
    std::unique_ptr<MolWriter> alignedWriter = nullptr;
    if (!opts.outMolPath.empty()) {
        alignedWriter = std::make_unique<MolWriter>(opts.outMolPath);
    }

    CSVWriter scoreWriter(opts.outScoresPath);
    scoreWriter.writeHeader({"Molecule_ID", "SMILES", "Shape_Overlap", "ESP_Tanimoto", "PC_Score", "RMSD", "Combined_Score"});

    VolumeOptimizer volOptimizer(refMol); 
    
    std::priority_queue<Hit> topHitsQueue;

    std::cout << "[INFO] Iniciando High-Throughput Virtual Screening (HTVS) via OpenMP (Streaming Mode)...\n";

    size_t batchSize = 10000;
    size_t totalProcessed = 0;
    
    while (true) {
        std::vector<Molecule> queryLibrary = SDFParser::loadBatch(sdfFile, batchSize);
        if (queryLibrary.empty()) break;
        
        #pragma omp parallel for schedule(dynamic) default(none) \
                shared(queryLibrary, refMol, volOptimizer, alignedWriter, scoreWriter, opts, topHitsQueue)
        for (size_t i = 0; i < queryLibrary.size(); ++i) {
            
            Molecule currentQuery = queryLibrary[i];
            std::vector<Molecule> conformers;

            if (opts.flexBonds) {
                conformers = Conformational::generateOnTheFly(currentQuery);
            } else {
                conformers.push_back(currentQuery);
            }

            AlignmentResult bestGlobalResult;
            Molecule bestAlignedMol = currentQuery;

            for (auto& conf : conformers) {
                AlignmentResult currentResult;

                Eigen::Isometry3d initialPose = HeuristicSearch::alignEGS(refMol, conf, currentResult.pcScore);
                conf.applyTransform(initialPose);

                // Calcular RMSD Kabsch para o log
                std::vector<Eigen::Vector3d> refPts, qryPts;
                size_t minAtoms = std::min(refMol.numAtoms(), conf.numAtoms());
                for (size_t k = 0; k < minAtoms; ++k) {
                    refPts.push_back(refMol.getAtoms()[k].pos);
                    qryPts.push_back(conf.getAtoms()[k].pos);
                }
                currentResult.rmsd = math::calculateRMSD(qryPts, refPts);

                AlignmentResult volResult = volOptimizer.optimizeRigidBody(conf);
                currentResult.shapeOverlapScore = volResult.shapeOverlapScore;
                currentResult.electroTanimoto = volResult.electroTanimoto;
                
                // Normalizar RMSD usando decaimento logístico (0 a 1)
                double rmsdNorm = 1.0 / (1.0 + currentResult.rmsd);
                
                // Refinamento do Score Híbrido Normalizado [0.0, 1.0]
                currentResult.combinedScore = (currentResult.shapeOverlapScore * 0.4) + 
                                              (currentResult.electroTanimoto * 0.3) + 
                                              (currentResult.pcScore * 0.1) +
                                              (rmsdNorm * 0.2);

                if (currentResult.combinedScore > bestGlobalResult.combinedScore) {
                    bestGlobalResult = currentResult;
                    bestAlignedMol = conf; 
                }
            }

            #pragma omp critical(write_output)
            {
                if (opts.maxHits > 0) {
                    // Modo Top N com Min-Heap
                    if (topHitsQueue.size() < (size_t)opts.maxHits) {
                        topHitsQueue.push({bestAlignedMol, bestGlobalResult});
                    } else if (bestGlobalResult.combinedScore > topHitsQueue.top().res.combinedScore) {
                        topHitsQueue.pop();
                        topHitsQueue.push({bestAlignedMol, bestGlobalResult});
                    }
                } else {
                    // Streaming mode nativo
                    if (alignedWriter) {
                        alignedWriter->write(bestAlignedMol);
                    }
                    scoreWriter.writeRow({
                        bestAlignedMol.id(),
                        "-", // SMILES gerado APENAS no Top N para preservar a velocidade extrema do streaming
                        std::to_string(bestGlobalResult.shapeOverlapScore),
                        std::to_string(bestGlobalResult.electroTanimoto),
                        std::to_string(bestGlobalResult.pcScore),
                        std::to_string(bestGlobalResult.rmsd),
                        std::to_string(bestGlobalResult.combinedScore)
                    });
                }
            }
        }
        
        totalProcessed += queryLibrary.size();
        std::cout << "\r[Progresso] " << totalProcessed << " moleculas processadas e alinhadas..." << std::flush;
    }
    std::cout << "\n";
    
    // Processamento Pos-Loop (Top N)
    if (opts.maxHits > 0) {
        std::cout << "[INFO] Processando e Gravando Top " << opts.maxHits << " hits...\n";
        
        std::vector<Hit> finalHits;
        while (!topHitsQueue.empty()) {
            finalHits.push_back(topHitsQueue.top());
            topHitsQueue.pop();
        }
        std::reverse(finalHits.begin(), finalHits.end());

        if (!opts.outDirPath.empty()) {
            std::filesystem::create_directories(opts.outDirPath);
        }

        for (const auto& hit : finalHits) {
            scoreWriter.writeRow({
                hit.mol.id(),
                SmilesGenerator::generate(hit.mol),
                std::to_string(hit.res.shapeOverlapScore),
                std::to_string(hit.res.electroTanimoto),
                std::to_string(hit.res.pcScore),
                std::to_string(hit.res.rmsd),
                std::to_string(hit.res.combinedScore)
            });

            if (!opts.outDirPath.empty()) {
                std::string molFile = opts.outDirPath + "/" + hit.mol.id() + ".sdf";
                MolWriter indivWriter(molFile);
                indivWriter.write(hit.mol);
            }
            
            if (alignedWriter) {
                alignedWriter->write(hit.mol);
            }
        }
    }

    std::cout << "[INFO] Processamento finalizado com sucesso!\n";
    return EXIT_SUCCESS;
}
