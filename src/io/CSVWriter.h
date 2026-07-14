#pragma once
#include <string>
#include <fstream>
#include <vector>

class CSVWriter {
private:
    std::ofstream m_file;

public:
    CSVWriter(const std::string& filepath);
    ~CSVWriter();
    
    void writeHeader(const std::vector<std::string>& headers);
    void writeRow(const std::vector<std::string>& values);
};
