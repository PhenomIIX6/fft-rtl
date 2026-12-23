#include "TriangleSignal.hpp"

#include <cmath>

double TriangleSignal::shape(double phaseTurns) const {
    const double f = phaseTurns - std::floor(phaseTurns);
    return 1.0 - 4.0 * std::fabs(f - 0.5);
}
