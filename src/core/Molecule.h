#pragma once
#include <vector>
#include <string>
#include <Eigen/Dense>
#include "Atom.h"
#include "Bond.h"

class Molecule {
private:
    std::string m_id;
    std::vector<Atom> m_atoms;
    std::vector<Bond> m_bonds;

public:
    Molecule() = default;
    Molecule(const std::string& id) : m_id(id) {}

    // Getters
    const std::string& id() const { return m_id; }
    void setId(const std::string& id) { m_id = id; }
    
    const std::vector<Atom>& getAtoms() const { return m_atoms; }
    std::vector<Atom>& getAtoms() { return m_atoms; }
    
    const std::vector<Bond>& getBonds() const { return m_bonds; }
    std::vector<Bond>& getBonds() { return m_bonds; }

    size_t numAtoms() const { return m_atoms.size(); }
    size_t numBonds() const { return m_bonds.size(); }

    void addAtom(const Atom& atom) { m_atoms.push_back(atom); }
    void addBond(const Bond& bond) { m_bonds.push_back(bond); }

    // Math transformations
    void applyTransform(const Eigen::Isometry3d& transform);
    
    // Check flexibility
    bool hasRotatableBonds() const;
    
    // Find atom by ID
    const Atom* getAtomById(int id) const;
};
