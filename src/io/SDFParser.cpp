#include "SDFParser.h"
#include <fstream>
#include <iostream>
#include <sstream>

std::vector<Molecule> SDFParser::loadBatch(std::ifstream& file, size_t batchSize) {
    std::vector<Molecule> batch;
    batch.reserve(batchSize);
    std::string line;

    while (batch.size() < batchSize && std::getline(file, line)) {
        // Linha 1: Nome (BindingDB as vezes deixa a 1a linha em branco)
        std::string molName = line;
        molName.erase(molName.find_last_not_of(" \n\r\t") + 1);
        
        // Se a primeira linha eh lixo puro e o arquivo acabou
        if (molName.empty() && file.eof()) break;
        
        if (molName.empty()) {
            molName = "Mol_" + std::to_string(std::rand() % 99999);
        }

        // Linha 2 e 3: Info e Commentarios
        if (!std::getline(file, line)) break;
        if (!std::getline(file, line)) break;

        // Linha 4: Contagens V2000
        if (!std::getline(file, line)) break;
        
        int numAtoms = 0, numBonds = 0;
        if (line.length() >= 6) {
            try {
                numAtoms = std::stoi(line.substr(0, 3));
                numBonds = std::stoi(line.substr(3, 3));
            } catch (...) {
                std::istringstream iss(line);
                iss >> numAtoms >> numBonds;
            }
        }

        Molecule mol(molName);

        // Ler Atomos
        for (int i = 0; i < numAtoms; ++i) {
            if (!std::getline(file, line)) break;
            if (line.length() >= 34) {
                try {
                    double x = std::stod(line.substr(0, 10));
                    double y = std::stod(line.substr(10, 10));
                    double z = std::stod(line.substr(20, 10));
                    
                    std::string sym = line.substr(31, 3);
                    sym.erase(sym.find_last_not_of(" \n\r\t") + 1);
                    sym.erase(0, sym.find_first_not_of(" \n\r\t"));
                    
                    mol.addAtom(Atom(i + 1, sym, Eigen::Vector3d(x, y, z)));
                } catch(...) {}
            }
        }

        // Ler Ligacoes
        for (int i = 0; i < numBonds; ++i) {
            if (!std::getline(file, line)) break;
            int a1 = 0, a2 = 0, type = 1;
            bool parsed = false;
            
            if (line.length() >= 9) {
                try {
                    a1 = std::stoi(line.substr(0, 3));
                    a2 = std::stoi(line.substr(3, 3));
                    type = std::stoi(line.substr(6, 3));
                    parsed = true;
                } catch(...) {}
            }
            
            if (!parsed) {
                std::istringstream iss(line);
                if (iss >> a1 >> a2 >> type) {
                    parsed = true;
                }
            }
            
            if (parsed) {
                mol.addBond(Bond(i + 1, a1, a2, type, type == 1));
            }
        }

        // Pular ate $$$$
        while (std::getline(file, line)) {
            if (line.find("$$$$") != std::string::npos) {
                break;
            }
        }

        if (mol.numAtoms() > 0) {
            batch.push_back(std::move(mol));
        }
    }

    return batch;
}

std::vector<Molecule> SDFParser::loadLibrary(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "[Error] Nao foi possivel abrir biblioteca SDF: " << filepath << std::endl;
        return {};
    }
    // Retrocompatibilidade: ler tudo de uma vez como um super lote
    return loadBatch(file, 999999999);
}
