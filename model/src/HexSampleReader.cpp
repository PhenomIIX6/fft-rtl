#include "HexSampleReader.hpp"

#include <fstream>
#include <stdexcept>

HexSampleReader::HexSampleReader(const std::string& path, Format format)
    : path(path), format(format) {}

Fixedpoint HexSampleReader::parseComponent(const std::string& token) const {
    const size_t expectedLength = (format.width() + 3) / 4;
    if (token.size() != expectedLength) {
        throw std::runtime_error(
            "hex input: expected token length " +
            std::to_string(expectedLength) + ", got " +
            std::to_string(token.size()));
    }

    try {
        return Fixedpoint(token, 16, format);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error("hex input: invalid token: " + token);
    }
}

std::vector<Complex> HexSampleReader::read(uint64_t expectedSamples) const {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("hex input: cannot open " + path);
    }

    std::vector<Complex> samples;
    std::string reToken;
    std::string imToken;

    while (file >> reToken) {
        if (!(file >> imToken)) {
            throw std::runtime_error("hex input: odd number of tokens");
        }

        samples.emplace_back(
            parseComponent(reToken),
            parseComponent(imToken));
    }

    if (samples.size() != expectedSamples) {
        throw std::runtime_error(
            "hex input: expected " + std::to_string(expectedSamples) +
            " samples, got " + std::to_string(samples.size()));
    }

    return samples;
}
