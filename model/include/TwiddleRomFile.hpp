#pragma once

#include "Complex.hpp"

#include <cstdint>
#include <string>
#include <vector>

class TwiddleRomFile {
public:
    TwiddleRomFile(const std::string& path, uint32_t n, Format format);

    const std::vector<Complex>& entries() const;

private:
    std::vector<Complex> rawEntries;
};
