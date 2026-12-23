#include "SawtoothSignal.hpp"

#include <cmath>

void SawtoothSignal::createSignal(const SignalParams& params) {
    PeriodicSignal::createSignal(params);
    falling = params.falling;
}

double SawtoothSignal::shape(double phaseTurns) const {
    const double f = phaseTurns - std::floor(phaseTurns);
    return falling ? (1.0 - 2.0 * f) : (2.0 * f - 1.0);
}
