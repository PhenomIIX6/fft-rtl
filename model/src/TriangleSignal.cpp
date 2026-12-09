#include "TriangleSignal.hpp"

#include <cmath>

void TriangleSignal::createSignal(const SignalParams& params) {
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

Sample TriangleSignal::next() {
    double t = freq * index + phase / (2 * M_PI);
    double f = t - floor(t);
    double wave = 1.0 - 4.0 * std::fabs(f - 0.5);
    ++index;
    return Sample{amp * peak * wave + offset, 0.0};
}
