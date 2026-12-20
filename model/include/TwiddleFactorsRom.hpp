#pragma once

#include "Complex.hpp"

#include <cstdint>
#include <vector>

class TwiddleFactorsRom {
public:
    TwiddleFactorsRom(const std::vector<Complex>& quadrant, uint32_t n);

    const Complex& operator[](uint32_t addr) const;

private:
    std::vector<Complex> table;
};
