#pragma once
#include "../core/Molecule.h"
#include <Eigen/Dense>

class HeuristicSearch {
public:
    // Retorna a transformacao rigida inicial e o PC-Score final na variavel pcScoreOut
    static Eigen::Isometry3d alignEGS(const Molecule& ref, const Molecule& query, double& pcScoreOut);
};
