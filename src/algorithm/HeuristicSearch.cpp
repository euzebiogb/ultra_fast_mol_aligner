#include "HeuristicSearch.h"
#include "../math/Transform.h"

Eigen::Isometry3d HeuristicSearch::alignEGS(const Molecule& ref, const Molecule& query, double& pcScoreOut) {
    pcScoreOut = 0.0;
    if (ref.numAtoms() == 0 || query.numAtoms() == 0) return Eigen::Isometry3d::Identity();

    std::vector<Eigen::Vector3d> refPts;
    std::vector<Eigen::Vector3d> qryPts;
    
    // Pareamento ingenuo para o PoC. No LS-align seria um Clique Search/Dynamic Programming.
    size_t minAtoms = std::min(ref.numAtoms(), query.numAtoms());
    for (size_t i = 0; i < minAtoms; ++i) {
        refPts.push_back(ref.getAtoms()[i].pos);
        qryPts.push_back(query.getAtoms()[i].pos);
    }

    Eigen::Isometry3d initialPose = math::calculateKabsch(qryPts, refPts);
    
    // PC-Score basico: baseado na distancia apos alinhamento
    double score = 0.0;
    for (size_t i = 0; i < minAtoms; ++i) {
        Eigen::Vector3d transformedQ = initialPose * query.getAtoms()[i].pos;
        double distSq = (transformedQ - ref.getAtoms()[i].pos).squaredNorm();
        score += 1.0 / (1.0 + distSq); 
    }
    pcScoreOut = score / std::max(ref.numAtoms(), query.numAtoms());

    return initialPose;
}
