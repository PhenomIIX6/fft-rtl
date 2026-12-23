#pragma once

#include "PeriodicSignal.hpp"

class SineSignal : public PeriodicSignal {
private:
    double shape(double phaseTurns) const override;
};
