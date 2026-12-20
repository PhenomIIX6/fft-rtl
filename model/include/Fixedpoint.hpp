#pragma once

#include <inttypes.h>
#include <gmpxx.h>
#include <stdexcept>
#include <string>

class Format {
public:
    Format(uint64_t width, uint64_t intWidth)
        : width_(width), intWidth_(intWidth) {
        if (width_ == 0 || intWidth_ == 0 || intWidth_ >= width_) {
            throw std::invalid_argument("invalid fixed-point format");
        }
    }

    uint64_t width() const { return width_; }
    uint64_t intWidth() const { return intWidth_; }
    uint64_t frac() const { return width_ - intWidth_; }

private:
    uint64_t width_;
    uint64_t intWidth_;
};

class Fixedpoint {
public:
    Fixedpoint(uint64_t fixedpoint, Format fmt);
    Fixedpoint(mpz_class fixedpoint, Format fmt);
    Fixedpoint(const std::string& code, int base, Format fmt);
    double getDouble() const;
    std::string getHexStr() const;
    mpz_class get() const;
    Format getFormat() const;
private:
    mpz_class value;
    Format fmt;
};

Fixedpoint operator-(const Fixedpoint& a);
Fixedpoint operator+(const Fixedpoint& a, const Fixedpoint& b);
Fixedpoint operator-(const Fixedpoint& a, const Fixedpoint& b);
Fixedpoint operator*(const Fixedpoint& a, const Fixedpoint& b);
Fixedpoint negateModulo(const Fixedpoint& value);
