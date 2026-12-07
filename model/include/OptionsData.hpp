#pragma once

#include "ISignal.hpp"

#include <stdint.h>
#include <string>

struct options_t {
    ISignal* signal = nullptr;
    uint64_t n = 0;
    uint64_t frames = 0;
    uint32_t width = 0;
    uint32_t intWidth = 0;
    std::string outPath;
};
