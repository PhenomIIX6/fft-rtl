#pragma once

#include "Complex.hpp"
#include "Fixedpoint.hpp"

#include <cstdint>
#include <string>
#include <vector>

using Frame = std::vector<Complex>;
using Frames = std::vector<Frame>;

class HexSampleReader {
public:
    HexSampleReader(const std::string& path, Format format);

    Frames read(uint64_t expectedFrames, uint32_t frameSize) const;

private:
    Fixedpoint parseComponent(const std::string& token) const;

    std::string path;
    Format format;
};
