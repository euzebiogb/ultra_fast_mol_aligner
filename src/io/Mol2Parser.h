#pragma once
#include "../core/Molecule.h"
#include <string>

class Mol2Parser {
public:
    static Molecule load(const std::string& filepath);
};
