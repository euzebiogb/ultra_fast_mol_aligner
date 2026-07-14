#include "VolumeOptimizer.h"

VolumeOptimizer::VolumeOptimizer(const Molecule& ref) : m_ref(ref), m_refSelfVolume(0.0), m_refSelfEsp(0.0) {
    for (const auto& atom : ref.getAtoms()) {
        m_refGaussians.push_back(math::Gaussian::fromAtom(atom));
    }
    
    // Calcula o Auto-Volume absoluto da Referencia (V_AA)
    for (const auto& g1 : m_refGaussians) {
        for (const auto& g2 : m_refGaussians) {
            m_refSelfVolume += math::calculateOverlap(g1, g2);
            m_refSelfEsp += math::calculateESPSimilarity(g1, g2);
        }
    }
}

AlignmentResult VolumeOptimizer::optimizeRigidBody(const Molecule& query) {
    AlignmentResult result;
    result.shapeOverlapScore = 0.0;
    result.electroTanimoto = 0.0;
    
    std::vector<math::Gaussian> queryGaussians;
    double querySelfVolume = 0.0;
    double querySelfEsp = 0.0;
    
    for (const auto& atom : query.getAtoms()) {
        queryGaussians.push_back(math::Gaussian::fromAtom(atom));
    }

    // Calcula Auto-Volume da Query (V_BB)
    for (const auto& g1 : queryGaussians) {
        for (const auto& g2 : queryGaussians) {
            querySelfVolume += math::calculateOverlap(g1, g2);
            querySelfEsp += math::calculateESPSimilarity(g1, g2);
        }
    }

    // Calcula o overlap cruzado real (V_AB)
    double shapeOverlap = 0.0;
    double espOverlap = 0.0;
    
    for (const auto& rg : m_refGaussians) {
        for (const auto& qg : queryGaussians) {
            shapeOverlap += math::calculateOverlap(rg, qg);
            espOverlap += math::calculateESPSimilarity(rg, qg);
        }
    }
    
    // Normalizacao Tanimoto de Volume: V_AB / (V_AA + V_BB - V_AB)
    double volDenom = m_refSelfVolume + querySelfVolume - shapeOverlap;
    if (volDenom > 0.0) {
        result.shapeOverlapScore = shapeOverlap / volDenom;
    }

    // Normalizacao Tanimoto Eletrostatico: 2*E_AB / (|E_AA| + |E_BB|)
    double espDenom = std::abs(m_refSelfEsp) + std::abs(querySelfEsp);
    if (espDenom > 0.0) {
        double rawEspTanimoto = (2.0 * espOverlap) / espDenom;
        // Faz o shift linear de [-1, 1] para [0, 1]
        result.electroTanimoto = (rawEspTanimoto + 1.0) / 2.0;
    } else {
        result.electroTanimoto = 0.5; // Neutro se nao houver cargas
    }
    
    result.finalTransform = Eigen::Isometry3d::Identity(); 
    return result;
}
