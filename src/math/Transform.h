#pragma once
#include <Eigen/Dense>
#include <vector>

namespace math {

// Calcula o RMSD e a matriz de rotacao otima (Algoritmo de Kabsch) 
// entre dois conjuntos de pontos pareados (mesmo tamanho).
// Retorna a transformacao que alinha P com Q.
inline Eigen::Isometry3d calculateKabsch(const std::vector<Eigen::Vector3d>& P, const std::vector<Eigen::Vector3d>& Q) {
    if (P.empty() || P.size() != Q.size()) return Eigen::Isometry3d::Identity();

    // 1. Calcula os centroides
    Eigen::Vector3d centroid_P = Eigen::Vector3d::Zero();
    Eigen::Vector3d centroid_Q = Eigen::Vector3d::Zero();
    for (size_t i = 0; i < P.size(); ++i) {
        centroid_P += P[i];
        centroid_Q += Q[i];
    }
    centroid_P /= P.size();
    centroid_Q /= Q.size();

    // 2. Centraliza os pontos e calcula a matriz de covariancia (H)
    Eigen::Matrix3d H = Eigen::Matrix3d::Zero();
    for (size_t i = 0; i < P.size(); ++i) {
        Eigen::Vector3d p = P[i] - centroid_P;
        Eigen::Vector3d q = Q[i] - centroid_Q;
        H += p * q.transpose(); // Produto externo
    }

    // 3. SVD na matriz H
    Eigen::JacobiSVD<Eigen::Matrix3d> svd(H, Eigen::ComputeFullU | Eigen::ComputeFullV);
    Eigen::Matrix3d V = svd.matrixV();
    Eigen::Matrix3d U = svd.matrixU();

    // 4. Calcula a rotacao R = V * U^T
    Eigen::Matrix3d R = V * U.transpose();

    // 5. Corrige possiveis reflexoes
    if (R.determinant() < 0) {
        V.col(2) *= -1.0;
        R = V * U.transpose();
    }

    // 6. Transforma a rotacao e a translacao em uma Isometry3d
    Eigen::Isometry3d transform = Eigen::Isometry3d::Identity();
    transform.linear() = R;
    transform.translation() = centroid_Q - R * centroid_P;

    return transform;
}

inline double calculateRMSD(const std::vector<Eigen::Vector3d>& P, const std::vector<Eigen::Vector3d>& Q) {
    if (P.empty() || P.size() != Q.size()) return 0.0;
    double sqDiffSum = 0.0;
    for (size_t i = 0; i < P.size(); ++i) {
        sqDiffSum += (P[i] - Q[i]).squaredNorm();
    }
    return std::sqrt(sqDiffSum / P.size());
}

} // namespace math
