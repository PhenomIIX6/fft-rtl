#include "doctest.h"
#include "Complex.hpp"
#include <vector>

namespace {
    typedef struct {
        Complex a;
        double re;
        double im;
        std::string reHex;
        std::string imHex;
    } complex_getter_testcase_t;

    typedef struct {
        Complex a;
        Complex b;
        Complex c;
    } complex_arithmetic_testcase_t;
}

TEST_CASE("Complex getter test Q2.14") {
    std::vector<complex_getter_testcase_t> cases;
    Format fmt {16, 2};

    cases.push_back({
        Complex(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)),
        0.625, 0.75, "2800", "3000"
    });
    cases.push_back({
        Complex(Fixedpoint(0xd800, fmt), Fixedpoint(0xf000, fmt)),
        -0.625, -0.25, "d800", "f000"
    });

    for(auto casee : cases) {
        Complex a = casee.a;
        CHECK(a.re.getDouble() == doctest::Approx(casee.re).epsilon(1e-6));
        CHECK(a.im.getDouble() == doctest::Approx(casee.im).epsilon(1e-6));
        CHECK(a.re.getHexStr() == casee.reHex);
        CHECK(a.im.getHexStr() == casee.imHex);
    }
}

TEST_CASE("Complex Q2.14 sum test") {
    std::vector<complex_arithmetic_testcase_t> cases;
    Format fmt {16, 2};
    Format outFmt {17, 3};

    cases.push_back({
        Complex(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)), // 0.625 + 0.75i
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0x3c00, outFmt), Fixedpoint(0x2000, outFmt)) // 0.9375 + 0.5i
    });
    cases.push_back({
        Complex(Fixedpoint(0xd800, fmt), Fixedpoint(0x3000, fmt)), // -0.625 + 0.75i
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0x1ec00, outFmt), Fixedpoint(0x2000, outFmt)) // -0.3125 + 0.5i
    });

    for(auto casee : cases) {
        Complex a = casee.a;
        Complex b = casee.b;
        Complex c = casee.c;
        Complex res = a + b;
        CHECK(res.re.getDouble() == doctest::Approx(c.re.getDouble()).epsilon(1e-6));
        CHECK(res.im.getDouble() == doctest::Approx(c.im.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Complex Q2.14 subtract test") {
    std::vector<complex_arithmetic_testcase_t> cases;
    Format fmt {16, 2};
    Format outFmt {17, 3};

    cases.push_back({
        Complex(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)), // 0.625 + 0.75i
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0x1400, outFmt), Fixedpoint(0x4000, outFmt)) // 0.3125 + 1.0i
    });
    cases.push_back({
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)), // 0.625 + 0.75i
        Complex(Fixedpoint(0x1ec00, outFmt), Fixedpoint(0x1c000, outFmt)) // -0.3125 - 1.0i
    });

    for(auto casee : cases) {
        Complex a = casee.a;
        Complex b = casee.b;
        Complex c = casee.c;
        Complex res = a - b;
        CHECK(res.re.getDouble() == doctest::Approx(c.re.getDouble()).epsilon(1e-6));
        CHECK(res.im.getDouble() == doctest::Approx(c.im.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Complex Q2.14 multiply test") {
    std::vector<complex_arithmetic_testcase_t> cases;
    Format fmt {16, 2};
    Format outFmt {32, 4};

    cases.push_back({
        Complex(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)), // 0.625 + 0.75i
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0x06200000, outFmt), Fixedpoint(0x01400000, outFmt)) // 0.3828125 + 0.078125i
    });
    cases.push_back({
        Complex(Fixedpoint(0xd800, fmt), Fixedpoint(0x3000, fmt)), // -0.625 + 0.75i
        Complex(Fixedpoint(0x1400, fmt), Fixedpoint(0xf000, fmt)), // 0.3125 - 0.25i
        Complex(Fixedpoint(0xffe00000, outFmt), Fixedpoint(0x06400000, outFmt)) // -0.0078125 + 0.390625i
    });

    for(auto casee : cases) {
        Complex a = casee.a;
        Complex b = casee.b;
        Complex c = casee.c;
        Complex res = a * b;
        CHECK(res.re.getDouble() == doctest::Approx(c.re.getDouble()).epsilon(1e-6));
        CHECK(res.im.getDouble() == doctest::Approx(c.im.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Complex unary minus test") {
    Format fmt {16, 2};
    Complex a(Fixedpoint(0x2800, fmt), Fixedpoint(0x3000, fmt)); // 0.625 + 0.75i
    Complex res = -a;
    CHECK(res.re.getDouble() == doctest::Approx(-0.625).epsilon(1e-6));
    CHECK(res.im.getDouble() == doctest::Approx(-0.75).epsilon(1e-6));
    CHECK(res.re.getHexStr() == "d800");
    CHECK(res.im.getHexStr() == "d000");
}
