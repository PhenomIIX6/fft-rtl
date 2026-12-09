#pragma once

#include "ISignal.hpp"
#include "SignalParams.hpp"

class SquareSignal : public ISignal {
public:
    void createSignal(const SignalParams& params) override;
    Sample next() override;

private:
    double amp;
    double peak;
    double offset;
    double freq;
    double phase;
    double duty;
    uint64_t index;
};
