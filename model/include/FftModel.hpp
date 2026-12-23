#pragma once

#include "Complex.hpp"
#include "IComplexFactory.hpp"
#include "ISampleSource.hpp"
#include "TwiddleFactorsRom.hpp"

#include <cstdint>
#include <optional>
#include <vector>

class FftModel : public ISampleSource {
public:
    FftModel(uint32_t n, IComplexFactory& factory, const TwiddleFactorsRom& twiddles);

    void startFrame(const std::vector<Complex>& frame) override;

    std::optional<ButterflyEvent> next() override;

    const std::vector<Complex>& result() const;

private:
    uint32_t n;
    IComplexFactory& factory;
    const TwiddleFactorsRom& twiddles;
    uint32_t log2n;
    std::vector<uint32_t> bitReverseIndex;

    uint64_t frameIndex = 0;
    uint64_t currentFrame = 0;

    std::vector<Complex> buffer;

    uint32_t stage = 0;
    uint32_t subarray = 0;
    uint32_t offset = 0;

    bool frameActive = false;
};
