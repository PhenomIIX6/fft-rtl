#pragma once

#include "Complex.hpp"

#include <cstdint>

struct ButterflyEvent {
    uint32_t stage;
    uint32_t subarray;
    uint32_t offset;
    uint64_t frame;
    uint64_t cycle;
    Complex left;
    Complex right;
};
