#include "FftModel.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace {

uint32_t reverseBits(uint32_t value, uint32_t bits) {
    uint32_t result = 0;
    for (uint32_t i = 0; i < bits; ++i) {
        result = (result << 1) | (value & 1u);
        value >>= 1;
    }
    return result;
}

} // namespace

FftModel::FftModel(uint32_t n, IComplexFactory& factory, const TwiddleFactorsRom& twiddles)
    : n(n),
      factory(factory),
      twiddles(twiddles),
      log2n(static_cast<uint32_t>(std::log2(static_cast<double>(n)))),
      bitReverseIndex(n) {
    for (uint32_t i = 0; i < n; ++i) {
        bitReverseIndex[i] = reverseBits(i, log2n);
    }
}

void FftModel::startFrame(const std::vector<Complex>& frame) {
    if (frame.size() != n) {
        throw std::invalid_argument("fft model: frame size must be N");
    }

    currentFrame = frameIndex++;

    buffer.clear();
    buffer.reserve(n);
    for (uint32_t addr = 0; addr < n; ++addr) {
        buffer.push_back(frame[bitReverseIndex[addr]]);
    }

    stage = 0;
    subarray = 0;
    offset = 0;
    frameActive = true;
}

std::optional<ButterflyEvent> FftModel::next() {
    if (!frameActive) {
        return std::nullopt;
    }

    const uint32_t halfSize = uint32_t(1) << stage;
    const uint32_t subarrayCount = n / (2 * halfSize);
    const uint32_t left = subarray * 2 * halfSize + offset;
    const uint32_t right = left + halfSize;
    const uint32_t twiddleAddr = offset << (log2n - stage - 1);

    const Complex tw0 = twiddles[twiddleAddr];
    const Complex tw1 = negateModulo(tw0);

    const std::pair<Complex, Complex> oldPair{buffer[left], buffer[right]};
    const std::pair<Complex, Complex> result =
        butterfly(factory, oldPair, {tw0, tw1});

    buffer[left] = result.first;
    buffer[right] = result.second;

    ButterflyEvent event{
        stage,
        subarray,
        offset,
        currentFrame,
        0,
        result.first,
        result.second
    };

    ++offset;
    if (offset == halfSize) {
        offset = 0;
        ++subarray;
        if (subarray == subarrayCount) {
            subarray = 0;
            ++stage;
            if (stage == log2n) {
                frameActive = false;
            }
        }
    }

    return event;
}

const std::vector<Complex>& FftModel::result() const {
    return buffer;
}
