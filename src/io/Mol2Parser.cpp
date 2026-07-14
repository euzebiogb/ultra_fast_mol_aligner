#include "Mol2Parser.h"
#include <fstream>
#include <iostream>
#include <sstream>

Molecule Mol2Parser::load(const std::string& filepath) {
    Molecule mol(filepath);
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "[Error] Nao foi possivel abrir Referencia MOL2: " << filepath << std::endl;
        return mol;
    }

    std::string line;
    int section = 0; // 0 = none, 1 = mol, 2 = atom, 3 = bond

    int atomCount = 0;
    int bondCount = 0;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        if (line.find("@<TRIPOS>MOLECULE") == 0) {
            section = 1;
            // Next line is name
            if (std::getline(file, line)) {
                std::string name = line;
                name.erase(name.find_last_not_of(" \n\r\t") + 1);
                mol.setId(name);
            }
            continue;
        } else if (line.find("@<TRIPOS>ATOM") == 0) {
            section = 2;
            continue;
        } else if (line.find("@<TRIPOS>BOND") == 0) {
            section = 3;
            continue;
        } else if (line[0] == '@') {
            section = 0;
            continue;
        }

        if (section == 2) {
            // ATOM parsing
            std::istringstream iss(line);
            int id;
            std::string name;
            double x, y, z;
            std::string type;
            iss >> id >> name >> x >> y >> z >> type;
            
            double charge = 0.0;
            std::string dummy;
            // Tenta extrair a carga parcial caso exista (alguns mol2 tem subs_id e subs_name antes)
            if (iss >> dummy >> dummy >> charge) {
                // Conseguiu extrair
            }

            mol.addAtom(Atom(id, name, Eigen::Vector3d(x, y, z), charge));
            atomCount++;
        } else if (section == 3) {
            // BOND parsing
            std::istringstream iss(line);
            int id, a1, a2;
            std::string type;
            iss >> id >> a1 >> a2 >> type;
            
            bool rotatable = (type == "1" || type == "am"); 
            mol.addBond(Bond(id, a1, a2, 1, rotatable));
            bondCount++;
        }
    }

    return mol;
}
