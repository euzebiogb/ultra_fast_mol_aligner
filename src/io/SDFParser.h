#pragma once
#include <vector>
#include <string>
#include "../core/Molecule.h"

class SDFParser {
public:
    // Retorna batch de N moléculas. Quando retornar vazio, atingiu EOF.
    static std::vector<Molecule> loadBatch(std::ifstream& file, size_t batchSize);
    
    // Mantém retrocompatibilidade para leitura total
    static std::vector<Molecule> loadLibrary(const std::string& filepath);
};
