#pragma once

#include <stdint.h>

class Quantizer {
public:
    Quantizer(uint32_t width, uint32_t intWidth);
    uint64_t toCode(double value) const;

private:
    double scale;
};
