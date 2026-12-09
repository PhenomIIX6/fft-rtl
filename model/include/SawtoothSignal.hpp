#pragma once

#include "ISignal.hpp"
#include "SignalParams.hpp"

class SawtoothSignal : public ISignal {
public:
    void createSignal(const SignalParams& params) override;
    Sample next() override;

private:
    double amp;
    double peak;
    double offset;
    double freq;
    double phase;
    bool falling;
    uint64_t index;
};
