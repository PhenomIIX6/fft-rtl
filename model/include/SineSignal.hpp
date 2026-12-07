#pragma once

#include "SignalParams.hpp"
#include "ISignal.hpp"

class SineSignal : public ISignal {
public:
    void createSignal(const SignalParams& params) override;
    Sample next() override;
private:
    double amp;
    double peak;
    double offset;
    double freq;
    double phase;
    uint64_t index;
};
