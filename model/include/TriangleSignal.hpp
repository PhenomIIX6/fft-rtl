#pragma once

#include "PeriodicSignal.hpp"

class TriangleSignal : public PeriodicSignal {
private:
    double shape(double phaseTurns) const override;
};
