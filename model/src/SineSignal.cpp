#include "SineSignal.hpp"

#include <cmath>

void SineSignal::createSignal(const SignalParams& params) {
    amp = params.amp;
    offset = params.offset;
    freq = params.freq;
    phase = params.phase;

    peak = 0;
    index = 0;
    int fracWidth = params.width - params.intWidth;
    peak += 1.0 - std::pow(2.0, -fracWidth);
    peak += std::pow(2.0, params.intWidth - 1) - 1.0;
}

double SineSignal::next() {
    double wave = std::sin(2.0 * M_PI * freq * static_cast<double>(index) + phase);
    ++index;
    return amp * peak * wave + offset;
}
