#include "SquareSignal.hpp"

#include <cmath>

void SquareSignal::createSignal(const SignalParams& params) {
    amp = params.amp;
    offset = params.offset;
    freq = params.freq;
    phase = params.phase;
    duty = params.duty;

    peak = 0;
    index = 0;
    int fracWidth = params.width - params.intWidth;
    peak += 1.0 - std::pow(2.0, -fracWidth);
    peak += std::pow(2.0, params.intWidth - 1) - 1.0;
}

Sample SquareSignal::next() {
    double t = freq * index + phase / (2 * M_PI);
    double f = t - floor(t);
    double wave = (f < duty) ? -1.0 : 1.0;
    ++index;
    return Sample{amp * peak * wave + offset, 0.0};
}
