#include "TwiddleRomFile.hpp"

#include <gmpxx.h>

#include <fstream>
#include <stdexcept>

TwiddleRomFile::TwiddleRomFile(const std::string& path, uint32_t n, Format format) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("twiddle file: cannot open " + path);
    }

    std::vector<std::string> tokens;
    std::string token;
    while (file >> token) {
        tokens.push_back(token);
    }

    const size_t expectedEntries = static_cast<size_t>(n / 4 + 1);
    if (tokens.size() != expectedEntries) {
        throw std::runtime_error(
            "twiddle file: expected " + std::to_string(expectedEntries) +
            " entries, got " + std::to_string(tokens.size()));
    }

    const uint32_t width = static_cast<uint32_t>(format.width());
    const size_t expectedTokenLength = static_cast<size_t>(width) * 2;

    rawEntries.reserve(expectedEntries);
    for (const std::string& current : tokens) {
        if (current.size() != expectedTokenLength) {
            throw std::runtime_error(
                "twiddle file: expected token length " +
                std::to_string(expectedTokenLength) + ", got " +
                std::to_string(current.size()));
        }

        const std::string reToken = current.substr(0, width);
        const std::string imToken = current.substr(width, width);

        rawEntries.emplace_back(
            Fixedpoint(reToken, 2, format),
            Fixedpoint(imToken, 2, format)
        );
    }
}

const std::vector<Complex>& TwiddleRomFile::entries() const {
    return rawEntries;
}
