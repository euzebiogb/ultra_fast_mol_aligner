#include "CSVWriter.h"

CSVWriter::CSVWriter(const std::string& filepath) {
    m_file.open(filepath);
}

CSVWriter::~CSVWriter() {
    if (m_file.is_open()) m_file.close();
}

void CSVWriter::writeHeader(const std::vector<std::string>& headers) {
    if (!m_file.is_open()) return;
    for (size_t i = 0; i < headers.size(); ++i) {
        m_file << headers[i];
        if (i < headers.size() - 1) m_file << ",";
    }
    m_file << "\n";
    m_file.flush();
}

void CSVWriter::writeRow(const std::vector<std::string>& values) {
    if (!m_file.is_open()) return;
    for (size_t i = 0; i < values.size(); ++i) {
        m_file << values[i];
        if (i < values.size() - 1) m_file << ",";
    }
    m_file << "\n";
    m_file.flush();
}
