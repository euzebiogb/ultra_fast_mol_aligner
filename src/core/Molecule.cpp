#include "Molecule.h"

void Molecule::applyTransform(const Eigen::Isometry3d& transform) {
    for (auto& atom : m_atoms) {
        atom.pos = transform * atom.pos;
    }
}

bool Molecule::hasRotatableBonds() const {
    for (const auto& bond : m_bonds) {
        if (bond.isRotatable) return true;
    }
    return false;
}

const Atom* Molecule::getAtomById(int id) const {
    for (const auto& atom : m_atoms) {
        if (atom.id == id) {
            return &atom;
        }
    }
    return nullptr;
}
