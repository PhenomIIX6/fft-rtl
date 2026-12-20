#pragma once

#include "Complex.hpp"
#include "IComplexFactory.hpp"
#include "TwiddleFactorsRom.hpp"

#include <cstdint>
#include <vector>

class FftModel {
public:
    FftModel(uint32_t n, IComplexFactory& factory, const TwiddleFactorsRom& twiddles);

    std::vector<Complex> transformFrame(const std::vector<Complex>& input) const;

private:
    uint32_t n;
    IComplexFactory& factory;
    const TwiddleFactorsRom& twiddles;
    uint32_t log2n;
    std::vector<uint32_t> bitReverseIndex;
};
