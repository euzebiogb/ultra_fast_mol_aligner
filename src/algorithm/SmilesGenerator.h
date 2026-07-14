#pragma once
#include "../core/Molecule.h"
#include <string>

class SmilesGenerator {
public:
    static std::string generate(const Molecule& mol);
};
