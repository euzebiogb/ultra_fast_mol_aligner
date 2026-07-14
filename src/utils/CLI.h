#pragma once
#include <string>

namespace CLI {

struct Options {
    std::string refMolPath;
    std::string queryLibraryPath;
    std::string outMolPath = ""; // Agora eh opcional (vazio)
    std::string outScoresPath = "scores.csv";
    std::string outDirPath = ""; // Diretorio para Top N individuais
    int maxHits = 0; // Quantidade de Top N (0 = desativado)
    bool flexBonds = false;
    bool isValid = false;
};

Options parseArgs(int argc, char** argv);
void printHelp();

}
