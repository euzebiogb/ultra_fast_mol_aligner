#pragma once
#include <string>
#include <Eigen/Dense>

struct Atom {
    int id; // 1-based index typically
    std::string type; // Element symbol or Sybyl atom type
    Eigen::Vector3d pos;
    double partialCharge;
    double radius; // vdW radius
    double mass;
    
    Atom(int _id, const std::string& _type, const Eigen::Vector3d& _pos, double _charge = 0.0)
        : id(_id), type(_type), pos(_pos), partialCharge(_charge), radius(1.5), mass(12.0) {
            // Inicialização simplificada baseada no tipo para cálculos rápidos
            std::string t = type;
            if (!t.empty() && t[0] == 'H') { radius = 1.2; mass = 1.0; if(_charge == 0.0) partialCharge = 0.05; }
            else if (!t.empty() && t[0] == 'C') { radius = 1.7; mass = 12.0; if(_charge == 0.0) partialCharge = -0.05; }
            else if (!t.empty() && t[0] == 'N') { radius = 1.55; mass = 14.0; if(_charge == 0.0) partialCharge = -0.3; }
            else if (!t.empty() && t[0] == 'O') { radius = 1.52; mass = 16.0; if(_charge == 0.0) partialCharge = -0.4; }
            else if (!t.empty() && t[0] == 'S') { radius = 1.8; mass = 32.0; if(_charge == 0.0) partialCharge = -0.2; }
            else if (!t.empty() && t[0] == 'P') { radius = 1.8; mass = 31.0; if(_charge == 0.0) partialCharge = 0.2; }
            else if (t.find("F") == 0) { radius = 1.47; mass = 19.0; if(_charge == 0.0) partialCharge = -0.4; }
            else if (t.find("Cl") == 0) { radius = 1.75; mass = 35.5; if(_charge == 0.0) partialCharge = -0.3; }
            else if (t.find("Br") == 0) { radius = 1.85; mass = 79.9; if(_charge == 0.0) partialCharge = -0.2; }
            else if (t.find("I") == 0) { radius = 1.98; mass = 126.9; if(_charge == 0.0) partialCharge = -0.1; }
        }
};
