#pragma once
#include <Eigen/Dense>

struct AlignmentResult {
    double shapeOverlapScore = 0.0;
    double electroTanimoto = 0.0;
    double pcScore = 0.0;
    double rmsd = 999.9;
    double combinedScore = 0.0;
    Eigen::Isometry3d finalTransform = Eigen::Isometry3d::Identity();
};
