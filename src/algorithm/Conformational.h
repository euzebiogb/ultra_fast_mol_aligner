#pragma once
#include <vector>
#include "../core/Molecule.h"

class Conformational {
public:
    // Gera conformacoes on-the-fly para rotatable bonds
    static std::vector<Molecule> generateOnTheFly(const Molecule& baseMol, int maxConformers = 50);
};
