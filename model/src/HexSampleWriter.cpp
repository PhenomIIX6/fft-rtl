#include "HexSampleWriter.hpp"

#include <stdexcept>

HexSampleWriter::HexSampleWriter(const std::string& path)
    : file(path, std::ios::out | std::ios::trunc) {
    if (!file) {
        throw std::runtime_error("hex output: cannot open " + path);
    }
}

void HexSampleWriter::write(const Complex& sample) {
    file << sample.re.getHexStr() << ' ' << sample.im.getHexStr() << '\n';
    if (!file) {
        throw std::runtime_error("hex output: write failed");
    }
}
