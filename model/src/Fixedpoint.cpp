#include <gmpxx.h>
#include <Fixedpoint.hpp>

#include <algorithm>
#include <cmath>

Fixedpoint::Fixedpoint(uint64_t fixedpoint, Format format)
    : fmt(format)
{
    const mpz_class limit = mpz_class(1) << format.width();
    mpz_class raw = mpz_class(fixedpoint) & (limit - 1);
    if (mpz_tstbit(raw.get_mpz_t(), format.width() - 1)) {
        raw -= limit;
    }
    value = raw;
}

Fixedpoint::Fixedpoint(mpz_class fixedpoint, Format format)
    : value(fixedpoint), fmt(format) {}

Fixedpoint::Fixedpoint(const std::string& code, int base, Format format)
    : fmt(format)
{
    mpz_class raw;
    if (mpz_set_str(raw.get_mpz_t(), code.c_str(), base) != 0) {
        throw std::invalid_argument("invalid fixed-point code");
    }

    const mpz_class limit = mpz_class(1) << format.width();
    if (raw < 0 || raw >= limit) {
        throw std::invalid_argument("fixed-point code does not fit format");
    }

    if (mpz_tstbit(raw.get_mpz_t(), format.width() - 1)) {
        raw -= limit;
    }
    value = raw;
}

double Fixedpoint::getDouble() const {
    const int fracBits = static_cast<int>(fmt.width()) - static_cast<int>(fmt.intWidth());
    return std::ldexp(value.get_d(), -fracBits);
}

std::string Fixedpoint::getHexStr() const {
    const mpz_class limit = mpz_class(1) << fmt.width();
    mpz_class raw = value;
    if (raw < 0) {
        raw += limit;
    }
    raw &= limit - 1;

    std::string s = raw.get_str(16);
    const size_t digits = (fmt.width() + 3) / 4;
    if (s.size() < digits) {
        s.insert(0, digits - s.size(), '0');
    }
    return s;
}

mpz_class Fixedpoint::get() const {
    return value;
}

Format Fixedpoint::getFormat() const {
    return fmt;
}

namespace {
    Fixedpoint addOrSub(const Fixedpoint& a, const Fixedpoint& b, bool subtract) {
        const Format fa = a.getFormat();
        const Format fb = b.getFormat();
        const uint64_t fracA = fa.frac();
        const uint64_t fracB = fb.frac();
        const uint64_t frac = std::max(fracA, fracB);

        mpz_class av = a.get();
        mpz_class bv = b.get();

        if (fracA < frac) {
            av <<= (frac - fracA);
        }
        if (fracB < frac) {
            bv <<= (frac - fracB);
        }

        const uint64_t intWidth = std::max(fa.intWidth(), fb.intWidth()) + 1;
        const Format outFmt{intWidth + frac, intWidth};

        mpz_class result;
        if (subtract) {
            result = av - bv;
        } else {
            result = av + bv;
        }

        return Fixedpoint(result, outFmt);
    }
} // namespace

Fixedpoint operator+(const Fixedpoint& a, const Fixedpoint& b) {
    return addOrSub(a, b, false);
}

Fixedpoint operator-(const Fixedpoint& a, const Fixedpoint& b) {
    return addOrSub(a, b, true);
}

Fixedpoint operator-(const Fixedpoint& a) {
    return Fixedpoint(-a.get(), a.getFormat());
}

Fixedpoint operator*(const Fixedpoint& a, const Fixedpoint& b) {
    const Format fa = a.getFormat();
    const Format fb = b.getFormat();
    const uint64_t frac = fa.frac() + fb.frac();
    const uint64_t intWidth = fa.intWidth() + fb.intWidth();

    mpz_class av = a.get();
    mpz_class bv = b.get();

    return Fixedpoint(av * bv, Format{intWidth + frac, intWidth});
}

Fixedpoint negateModulo(const Fixedpoint& value) {
    const Format format = value.getFormat();
    const mpz_class mod = mpz_class(1) << format.width();
    mpz_class raw = (-value.get()) % mod;
    if (raw < 0) {
        raw += mod;
    }
    if (mpz_tstbit(raw.get_mpz_t(), format.width() - 1)) {
        raw -= mod;
    }
    return Fixedpoint(raw, format);
}
