#pragma once

#include "Complex.hpp"

class IComplexFactory {
public:
    virtual ~IComplexFactory() = default;
    virtual Complex create(const Complex& value) const = 0;
};
