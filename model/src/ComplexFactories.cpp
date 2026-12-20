#include "ComplexFactories.hpp"

#include <gmpxx.h>

namespace {
    mpz_class wrapToFormat(const mpz_class& code, const Format& fmt) {
        const mpz_class mod = mpz_class(1) << fmt.width();
        mpz_class raw = code % mod;
        if (raw < 0) {
            raw += mod;
        }
        if (mpz_tstbit(raw.get_mpz_t(), fmt.width() - 1)) {
            raw -= mod;
        }
        return raw;
    }

    mpz_class clampToFormat(const mpz_class& code, const Format& fmt) {
        const mpz_class min = -(mpz_class(1) << (fmt.width() - 1));
        const mpz_class max = (mpz_class(1) << (fmt.width() - 1)) - 1;
        if (code < min) {
            return min;
        }
        if (code > max) {
            return max;
        }
        return code;
    }

    int64_t shiftAmount(const Format& in, const Format& out, uint64_t radixOutScale) {
        return static_cast<int64_t>(in.frac())
             - static_cast<int64_t>(out.frac())
             + static_cast<int64_t>(radixOutScale);
    }
} // namespace

RoundingComplexFactory::RoundingComplexFactory(
    Format outFormat,
    bool saturation,
    uint64_t radixOutScale)
    : outFormat(outFormat),
      saturation(saturation),
      radixOutScale(radixOutScale) {}

Complex RoundingComplexFactory::create(const Complex& value) const {
    auto roundOne = [this](const Fixedpoint& x) -> Fixedpoint {
        const Format inFormat = x.getFormat();
        const int64_t shift = shiftAmount(inFormat, outFormat, radixOutScale);
        const mpz_class code = wrapToFormat(x.get(), inFormat);

        mpz_class resultCode;

        if (shift > 0) {
            const uint64_t s = static_cast<uint64_t>(shift);
            mpz_class q;
            mpz_class rem;

            mpz_fdiv_q_2exp(q.get_mpz_t(), code.get_mpz_t(), s);
            mpz_fdiv_r_2exp(rem.get_mpz_t(), code.get_mpz_t(), s);

            const mpz_class half = mpz_class(1) << (s - 1);
            if (rem > half || (rem == half && mpz_odd_p(q.get_mpz_t()))) {
                q += 1;
            }
            resultCode = q;
        } 
        else if (shift == 0) {
            resultCode = code;
        } 
        else {
            resultCode = code << static_cast<uint64_t>(-shift);
        }

        const mpz_class finalCode = saturation
            ? clampToFormat(resultCode, outFormat)
            : wrapToFormat(resultCode, outFormat);

        return Fixedpoint(finalCode, outFormat);
    };

    return Complex(roundOne(value.re), roundOne(value.im));
}

TruncatingComplexFactory::TruncatingComplexFactory(
    Format outFormat,
    bool saturation,
    uint64_t radixOutScale)
    : outFormat(outFormat),
      saturation(saturation),
      radixOutScale(radixOutScale) {}

Complex TruncatingComplexFactory::create(const Complex& value) const {
    auto truncateOne = [this](const Fixedpoint& x) -> Fixedpoint {
        const Format inFormat = x.getFormat();
        const int64_t shift = shiftAmount(inFormat, outFormat, radixOutScale);
        const mpz_class code = wrapToFormat(x.get(), inFormat);

        mpz_class resultCode;

        if (shift > 0) {
            mpz_fdiv_q_2exp(
                resultCode.get_mpz_t(),
                code.get_mpz_t(),
                static_cast<uint64_t>(shift));
        } 
        else if (shift == 0) {
            resultCode = code;
        } 
        else {
            resultCode = code << static_cast<uint64_t>(-shift);
        }

        const mpz_class finalCode = saturation
            ? clampToFormat(resultCode, outFormat)
            : wrapToFormat(resultCode, outFormat);

        return Fixedpoint(finalCode, outFormat);
    };

    return Complex(truncateOne(value.re), truncateOne(value.im));
}
