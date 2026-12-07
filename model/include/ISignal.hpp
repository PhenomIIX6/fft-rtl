#pragma once

#include "Sample.hpp"
#include "SignalParams.hpp"

class ISignal {
public:
    virtual ~ISignal() = default;

    virtual void createSignal(const SignalParams& params) = 0;
    virtual Sample next() = 0;
};
