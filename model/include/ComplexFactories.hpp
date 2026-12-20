#pragma once

#include "IComplexFactory.hpp"
#include "Fixedpoint.hpp"

class RoundingComplexFactory : public IComplexFactory {
public:
    explicit RoundingComplexFactory(
        Format outFormat,
        bool saturation = true,
        uint64_t radixOutScale = 1);

    Complex create(const Complex& value) const override;

private:
    Format outFormat;
    bool saturation;
    uint64_t radixOutScale;
};

class TruncatingComplexFactory : public IComplexFactory {
public:
    explicit TruncatingComplexFactory(
        Format outFormat,
        bool saturation = true,
        uint64_t radixOutScale = 1);

    Complex create(const Complex& value) const override;

private:
    Format outFormat;
    bool saturation;
    uint64_t radixOutScale;
};
