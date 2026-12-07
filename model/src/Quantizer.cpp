#include "Quantizer.hpp"

#include <cmath>

Quantizer::Quantizer(uint32_t width, uint32_t intWidth) {
    uint32_t fracBits = width - intWidth;
    scale = pow(2.0, fracBits);
}

uint64_t Quantizer::toCode(double value) const {
    return (uint64_t)(int64_t)nearbyint(value * scale);
}
