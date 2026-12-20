#include "TwiddleFactorsRom.hpp"

#include <gmpxx.h>

#include <cmath>

namespace {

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

Complex rotateTwiddle(const Complex& value, uint32_t control) {
    switch (control) {
        case 0:
            return value;
        case 1:
            return Complex(negateModulo(value.im), value.re);
        case 2:
            return Complex(negateModulo(value.re), negateModulo(value.im));
        case 3:
            return Complex(value.im, negateModulo(value.re));
        default:
            return Complex(Fixedpoint(mpz_class(0), value.re.getFormat()),
                           Fixedpoint(mpz_class(0), value.im.getFormat()));
    }
}

} // namespace

TwiddleFactorsRom::TwiddleFactorsRom(const std::vector<Complex>& quadrant, uint32_t n) {
    const uint64_t log2n = static_cast<uint64_t>(std::log2(n));
    const uint64_t quarter = n / 4;
    const uint64_t lsbMask = quarter - 1;

    table.reserve(n);
    for (size_t addr = 0; addr < n; ++addr) {
        const uint64_t lsbAddr = addr & lsbMask;
        const uint64_t msbAddr = addr >> (log2n - 2);
        const bool special = (lsbAddr == 0) && ((msbAddr & 1u) != 0);

        const uint64_t romIndex = special ? quarter : lsbAddr;
        const uint64_t control = special ? ((msbAddr - 1u) & 3u) : msbAddr;

        table.push_back(rotateTwiddle(quadrant[romIndex], control));
    }
}

const Complex& TwiddleFactorsRom::operator[](size_t addr) const {
    return table.at(addr);
}
