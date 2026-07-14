#include "Conformational.h"

std::vector<Molecule> Conformational::generateOnTheFly(const Molecule& baseMol, int maxConformers) {
    std::vector<Molecule> conformers;
    conformers.push_back(baseMol); // Sempre inclui a original

    // Implementacao conceitual: No CSAlign iterariamos as bonds rotacionaveis
    // e gerariamos poses aplicando Eigen::AngleAxisd. 
    // Retornamos a original na prova de conceito (PoC).
    return conformers;
}
