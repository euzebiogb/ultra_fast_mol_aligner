#pragma once
#include "../core/Molecule.h"
#include "../math/Gaussian.h"
#include "AlignmentResult.h"
#include <vector>

class VolumeOptimizer {
private:
    const Molecule& m_ref;
    std::vector<math::Gaussian> m_refGaussians;
    double m_refSelfVolume;
    double m_refSelfEsp;

public:
    VolumeOptimizer(const Molecule& ref);
    
    // Refina uma pose de tentativa e retorna os scores
    AlignmentResult optimizeRigidBody(const Molecule& query);
};
