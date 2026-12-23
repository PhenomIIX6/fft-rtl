#include "PeriodicSignal.hpp"

#include <cmath>

namespace {
constexpr double PI = 3.14159265358979323846;
}

void PeriodicSignal::createSignal(const SignalParams& params) {
    amp = params.amp;
    offset = params.offset;
    freq = params.freq;
    phaseTurns = params.phase / (2.0 * PI);
    index = 0;

    const int fracWidth = static_cast<int>(params.width) -
                          static_cast<int>(params.intWidth);
    peak = (1.0 - std::pow(2.0, -fracWidth))
         + (std::pow(2.0, params.intWidth - 1) - 1.0);
}

Sample PeriodicSignal::next() {
    const double t = freq * static_cast<double>(index) + phaseTurns;
    const double re = shape(t);
    const double im = shape(t + 0.25);
    ++index;

    const double scale = amp * peak;
    return Sample{scale * re + offset, scale * im};
}
