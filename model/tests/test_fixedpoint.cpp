#include "doctest.h"
#include "Fixedpoint.hpp"
#include <vector>


namespace {
    typedef struct {
        Fixedpoint a;
        double d;
        std::string hex;
    } getter_testcase_t;

    typedef struct {
        Fixedpoint a;
        Fixedpoint b;
        Fixedpoint c;
    } arithmetic_testcase_t;
}


TEST_CASE("Fixedpoint getter test Q2.14") {
    std::vector<getter_testcase_t> cases;

    Format fmt {16, 2};

    cases.push_back({Fixedpoint(0x2800, fmt), 0.625, "2800"});
    cases.push_back({Fixedpoint(0x3000, fmt), 0.75, "3000"});
    cases.push_back({Fixedpoint(0x1400, fmt), 0.3125, "1400"});
    cases.push_back({Fixedpoint(0xd800, fmt), -0.625, "d800"});
    cases.push_back({Fixedpoint(0xf000, fmt), -0.25, "f000"});

    for(auto casee : cases) {
        Fixedpoint a = casee.a;
        double d = casee.d;
        std::string hex = casee.hex;
        CHECK(a.getDouble() == doctest::Approx(d).epsilon(1e-6));
        CHECK(a.getHexStr() == hex);
    }
} 

TEST_CASE("Fixedpoint Q2.14 sum test") {
    std::vector<arithmetic_testcase_t> cases;
    Format fmt {16, 2};

    cases.push_back({
        Fixedpoint(0x2800, fmt), // 0.625
        Fixedpoint(0x3000, fmt), // 0.75
        Fixedpoint(0x5800, fmt) // 1.375
    });
    
    for(auto casee : cases) {
        Fixedpoint a = casee.a;
        Fixedpoint b = casee.b;
        Fixedpoint c = casee.c;
        CHECK((a + b).getDouble() == doctest::Approx(c.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Fixedpoint Q2.14 subtract test") {
    std::vector<arithmetic_testcase_t> cases;
    Format fmt {16, 2};

    cases.push_back({
        Fixedpoint(0x3000, fmt), // 0.75
        Fixedpoint(0x2800, fmt), // 0.625
        Fixedpoint(0x0800, fmt)  // 0.125
    });
    cases.push_back({
        Fixedpoint(0x2800, fmt), // 0.625
        Fixedpoint(0x3000, fmt), // 0.75
        Fixedpoint(0xf800, fmt)  // -0.125
    });

    for(auto casee : cases) {
        Fixedpoint a = casee.a;
        Fixedpoint b = casee.b;
        Fixedpoint c = casee.c;
        CHECK((a - b).getDouble() == doctest::Approx(c.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Fixedpoint Q2.14 multiply test") {
    std::vector<arithmetic_testcase_t> cases;
    Format fmt {16, 2};

    cases.push_back({
        Fixedpoint(0x2800, fmt), // 0.625
        Fixedpoint(0x3000, fmt), // 0.75
        Fixedpoint(0x07800000, Format{32, 4}) // 0.46875
    });
    cases.push_back({
        Fixedpoint(0xd800, fmt), // -0.625
        Fixedpoint(0x3000, fmt), // 0.75
        Fixedpoint(0xf8800000, Format{32, 4}) // -0.46875
    });

    for(auto casee : cases) {
        Fixedpoint a = casee.a;
        Fixedpoint b = casee.b;
        Fixedpoint c = casee.c;
        CHECK((a * b).getDouble() == doctest::Approx(c.getDouble()).epsilon(1e-6));
    }
}

TEST_CASE("Fixedpoint unary minus test") {
    Format fmt {16, 2};
    Fixedpoint a(0x2800, fmt); // 0.625
    CHECK((-a).getDouble() == doctest::Approx(-0.625).epsilon(1e-6));
}

TEST_CASE("Fixedpoint string constructor test") {
    Format fmt {16, 2};

    CHECK(Fixedpoint("2800", 16, fmt).getDouble() == doctest::Approx(0.625).epsilon(1e-6));
    CHECK(Fixedpoint("d800", 16, fmt).getDouble() == doctest::Approx(-0.625).epsilon(1e-6));

    Format fmt17 {17, 3};
    Fixedpoint negative("1abcd", 16, fmt17);
    CHECK(negative.get().get_si() == -21555);
    CHECK(negative.getHexStr() == "1abcd");

    CHECK_THROWS_AS(Fixedpoint("abcd0", 16, fmt17), std::invalid_argument);
    CHECK_THROWS_AS(Fixedpoint("zz", 16, fmt), std::invalid_argument);
}
