#pragma once

#include "ISignal.hpp"
#include "SignalParams.hpp"

#include <cstdint>

class PeriodicSignal : public ISignal {
public:
    void createSignal(const SignalParams& params) override;
    Sample next() override;

protected:
    virtual double shape(double phaseTurns) const = 0;

    double amp = 0.0;
    double peak = 0.0;
    double offset = 0.0;
    double freq = 0.0;
    double phaseTurns = 0.0;
    uint64_t index = 0;
};
