#pragma once

#include <cstdint>

class IRandomSource {
public:
    virtual ~IRandomSource() = default;

    virtual void seed(uint64_t seedValue) = 0;
    virtual double uniform() = 0;
    virtual double gaussian() = 0;
};
