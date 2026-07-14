#include "CLI.h"
#include <iostream>
#include <cstring>

namespace CLI {

void printHelp() {
    std::cout << "Super Aligner HTVS (ShaEP + CSAlign + LS-align)\n"
              << "Uso: ./super_aligner [opcoes]\n"
              << "Opcoes obrigatorias:\n"
              << "  --ref <arquivo>       Molecula de referencia (ex: target.mol2)\n"
              << "  --query <arquivo>     Biblioteca de moleculas query (ex: lib.sdf)\n"
              << "Opcoes adicionais:\n"
              << "  --out_mol <arquivo>   Onde salvar os alinhamentos (Opcional, formato SDF)\n"
              << "  --out_scores <arquivo> Onde salvar o CSV de scores (default: scores.csv)\n"
              << "  --flex-bonds <true/false> Ativar flexibilidade CSAlign (default: false)\n";
}

Options parseArgs(int argc, char** argv) {
    Options opts;
    bool hasRef = false;
    bool hasQuery = false;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--ref") == 0 && i + 1 < argc) {
            opts.refMolPath = argv[++i];
            hasRef = true;
        } else if (std::strcmp(argv[i], "--query") == 0 && i + 1 < argc) {
            opts.queryLibraryPath = argv[++i];
            hasQuery = true;
        } else if (std::strcmp(argv[i], "--out_mol") == 0 && i + 1 < argc) {
            opts.outMolPath = argv[++i];
        } else if (std::strcmp(argv[i], "--out_scores") == 0 && i + 1 < argc) {
            opts.outScoresPath = argv[++i];
        } else if (std::strcmp(argv[i], "--dir") == 0 && i + 1 < argc) {
            opts.outDirPath = argv[++i];
        } else if (std::strcmp(argv[i], "--max") == 0 && i + 1 < argc) {
            opts.maxHits = std::stoi(argv[++i]);
        } else if (std::strcmp(argv[i], "--flex-bonds") == 0 && i + 1 < argc) {
            std::string val = argv[++i];
            opts.flexBonds = (val == "true" || val == "1");
        }
    }
    
    opts.isValid = (hasRef && hasQuery);
    return opts;
}

}
