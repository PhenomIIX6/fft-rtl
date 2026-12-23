#pragma once

#include "PeriodicSignal.hpp"

class SquareSignal : public PeriodicSignal {
public:
    void createSignal(const SignalParams& params) override;

private:
    double shape(double phaseTurns) const override;

    double duty = 0.5;
};
