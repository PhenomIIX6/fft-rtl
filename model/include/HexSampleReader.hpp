#pragma once

#include "Complex.hpp"
#include "Fixedpoint.hpp"

#include <cstdint>
#include <string>
#include <vector>

class HexSampleReader {
public:
    HexSampleReader(const std::string& path, Format format);

    std::vector<Complex> read(uint64_t expectedSamples) const;

private:
    Fixedpoint parseComponent(const std::string& token) const;

    std::string path;
    Format format;
};
