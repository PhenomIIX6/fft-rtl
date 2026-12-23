#pragma once

#include "PeriodicSignal.hpp"

class SawtoothSignal : public PeriodicSignal {
public:
    void createSignal(const SignalParams& params) override;

private:
    double shape(double phaseTurns) const override;

    bool falling = false;
};
