#pragma once
#include "../core/Molecule.h"
#include <string>
#include <fstream>

class MolWriter {
private:
    std::string m_filepath;
    std::ofstream m_file;

public:
    MolWriter(const std::string& filepath);
    ~MolWriter();
    
    void write(const Molecule& mol);
};
