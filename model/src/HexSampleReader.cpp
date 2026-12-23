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

Frames HexSampleReader::read(uint64_t expectedFrames, uint32_t frameSize) const {
    if (frameSize == 0) {
        throw std::invalid_argument("hex input: frame size must be > 0");
    }

    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("hex input: cannot open " + path);
    }

    Frames frames;
    frames.reserve(static_cast<size_t>(expectedFrames));

    std::string reToken;
    std::string imToken;
    uint64_t sampleCount = 0;

    while (file >> reToken) {
        if (!(file >> imToken)) {
            throw std::runtime_error("hex input: odd number of tokens");
        }

        if (sampleCount % frameSize == 0) {
            frames.emplace_back();
        }

        frames.back().emplace_back(
            parseComponent(reToken),
            parseComponent(imToken));
        ++sampleCount;
    }

    const uint64_t expectedSamples = expectedFrames * frameSize;
    if (sampleCount != expectedSamples) {
        throw std::runtime_error(
            "hex input: expected frames=" + std::to_string(expectedFrames) +
            " frame_size=" + std::to_string(frameSize) +
            " (" + std::to_string(expectedSamples) + " samples), got " +
            std::to_string(sampleCount) + " samples");
    }

    return frames;
}
