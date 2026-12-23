#include "SquareSignal.hpp"

#include <cmath>

void SquareSignal::createSignal(const SignalParams& params) {
    PeriodicSignal::createSignal(params);
    duty = params.duty;
}

double SquareSignal::shape(double phaseTurns) const {
    const double f = phaseTurns - std::floor(phaseTurns);
    return (f < duty) ? -1.0 : 1.0;
}
