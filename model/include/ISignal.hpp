#pragma once

#include "SignalParams.hpp"

class ISignal {
public:
    virtual ~ISignal() = default;

    virtual void createSignal(const SignalParams& params) = 0;
    virtual double next() = 0;
};
