#include "SineSignal.hpp"

#include <cmath>

namespace {
constexpr double PI = 3.14159265358979323846;
}

double SineSignal::shape(double phaseTurns) const {
    return std::sin(2.0 * PI * phaseTurns);
}
