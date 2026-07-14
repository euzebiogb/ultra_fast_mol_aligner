#include "MolWriter.h"
#include <iostream>
#include <iomanip>

MolWriter::MolWriter(const std::string& filepath) : m_filepath(filepath) {
    m_file.open(filepath);
}

MolWriter::~MolWriter() {
    if (m_file.is_open()) m_file.close();
}

void MolWriter::write(const Molecule& mol) {
    if (!m_file.is_open()) return;
    
    // Header V2000
    m_file << mol.id() << "\n";
    m_file << "  SuperAligner\n\n";
    
    // Counts line (V2000)
    m_file << std::setw(3) << mol.numAtoms()
           << std::setw(3) << mol.numBonds()
           << "  0  0  0  0  0  0  0  0999 V2000\n";
           
    // Atoms block
    for (const auto& atom : mol.getAtoms()) {
        m_file << std::fixed << std::setprecision(4) 
               << std::setw(10) << atom.pos.x() 
               << std::setw(10) << atom.pos.y() 
               << std::setw(10) << atom.pos.z() 
               << " " << std::setw(3) << std::left << atom.type << std::right
               << " 0  0  0  0  0  0  0  0  0  0  0  0\n";
    }
    
    // Bonds block
    for (const auto& bond : mol.getBonds()) {
        m_file << std::setw(3) << bond.atom1Id
               << std::setw(3) << bond.atom2Id
               << std::setw(3) << bond.type
               << "  0  0  0  0\n";
    }
    
    // Terminator
    m_file << "$$$$\n";
    m_file.flush();
}
