#pragma once
#include <Eigen/Dense>
#include <cmath>
#include "../core/Atom.h"

namespace math {

struct Gaussian {
    Eigen::Vector3d center;
    double alpha; // Largura da gaussiana
    double p;     // Peso (volume)
    double esp;   // Potencial Eletrostático
    
    Gaussian(const Eigen::Vector3d& c, double a, double weight, double charge = 0.0)
        : center(c), alpha(a), p(weight), esp(charge) {}
        
    // Construtor direto a partir de um Atom
    // A aproximação de volume de Grant & Pickup: p ≈ 2.7, alpha ≈ 2.41 / R^2
    static Gaussian fromAtom(const Atom& atom) {
        double alpha = 2.41 / (atom.radius * atom.radius);
        double p = 2.7 * atom.radius * atom.radius * atom.radius; // Aproximacao do volume real
        return Gaussian(atom.pos, alpha, p, atom.partialCharge);
    }
};

// Calcula a sobreposição exata e analítica entre duas funções Gaussianas
inline double calculateOverlap(const Gaussian& g1, const Gaussian& g2) {
    double distSq = (g1.center - g2.center).squaredNorm();
    double alphaSum = g1.alpha + g2.alpha;
    
    // Formula analitica da integral do produto de duas Gaussianas
    double exponent = - (g1.alpha * g2.alpha / alphaSum) * distSq;
    double prefactor = g1.p * g2.p * std::pow(M_PI / alphaSum, 1.5);
    
    return prefactor * std::exp(exponent);
}

// Calcula a similaridade de potencial eletrostatico entre dois atomos modelados como gaussianas
inline double calculateESPSimilarity(const Gaussian& g1, const Gaussian& g2) {
    // Usando uma heuristica simplificada: similaridade so faz sentido se houver sobreposicao de volume
    double volumeOverlap = calculateOverlap(g1, g2);
    // Produto das cargas
    return volumeOverlap * g1.esp * g2.esp; 
}

} // namespace math
