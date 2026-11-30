#pragma once

#include <cstdint>

enum class Distribution { Uniform, Gaussian };

struct SignalParams {
    std::uint64_t n = 0;
    std::uint64_t frames = 0;
    std::uint32_t width = 0;
    std::uint32_t intWidth = 0;
    double freq = 0.1;
    double amp = 0.5;
    double phase = 0.0;
    double offset = 0.0;
    double duty = 0.5;
    bool falling = false;
    double level = 0.0;
    Distribution distribution = Distribution::Uniform;
    double scale = 0.5;
    double mean = 0.0;
    std::uint64_t seed = 1;
};
