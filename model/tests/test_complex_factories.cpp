#include "doctest.h"
#include "ComplexFactories.hpp"
#include <vector>

namespace {
    typedef struct {
        int code;
        int64_t expected;
    } quantization_testcase_t;

    Complex makeInput(int re, int im, Format fmt) {
        return Complex(
            Fixedpoint(static_cast<uint64_t>(re), fmt),
            Fixedpoint(static_cast<uint64_t>(im), fmt));
    }
}

TEST_CASE("RoundingComplexFactory Q3.5 -> Q2.3 ties to even") {
    Format inFmt {8, 3};   // Q3.5
    Format outFmt {5, 2};  // Q2.3
    RoundingComplexFactory factory(outFmt, false, 0);

    std::vector<quantization_testcase_t> cases;
    cases.push_back({6, 2});    // 1.5 -> 2
    cases.push_back({10, 2});   // 2.5 -> 2 (even)
    cases.push_back({14, 4});   // 3.5 -> 4
    cases.push_back({-5, -1});  // -1.25 -> -1
    cases.push_back({-10, -2}); // -2.5 -> -2 (even)
    cases.push_back({-14, -4}); // -3.5 -> -4

    for (auto casee : cases) {
        Complex in = makeInput(casee.code, casee.code, inFmt);
        Complex out = factory.create(in);
        CHECK(out.re.get().get_si() == casee.expected);
        CHECK(out.im.get().get_si() == casee.expected);
    }
}

TEST_CASE("TruncatingComplexFactory Q3.5 -> Q2.3") {
    Format inFmt {8, 3};   // Q3.5
    Format outFmt {5, 2};  // Q2.3
    TruncatingComplexFactory factory(outFmt, false, 0);

    std::vector<quantization_testcase_t> cases;
    cases.push_back({6, 1});
    cases.push_back({10, 2});
    cases.push_back({14, 3});
    cases.push_back({-5, -2});
    cases.push_back({-10, -3});
    cases.push_back({-14, -4});

    for (auto casee : cases) {
        Complex in = makeInput(casee.code, casee.code, inFmt);
        Complex out = factory.create(in);
        CHECK(out.re.get().get_si() == casee.expected);
        CHECK(out.im.get().get_si() == casee.expected);
    }
}

TEST_CASE("Complex factories saturation") {
    Format inFmt {8, 3};   // Q3.5
    Format outFmt {5, 2};  // Q2.3, range [-16, 15] codes
    RoundingComplexFactory rounded(outFmt, true, 0);
    TruncatingComplexFactory truncated(outFmt, true, 0);

    Complex positive = makeInput(64, 64, inFmt);   // 16 -> overflow
    Complex negative = makeInput(-96, -96, inFmt); // -24 -> overflow

    Complex rPos = rounded.create(positive);
    Complex tPos = truncated.create(positive);
    Complex rNeg = rounded.create(negative);
    Complex tNeg = truncated.create(negative);

    CHECK(rPos.re.get().get_si() == 15);
    CHECK(rPos.im.get().get_si() == 15);
    CHECK(tPos.re.get().get_si() == 15);
    CHECK(tPos.im.get().get_si() == 15);
    CHECK(rNeg.re.get().get_si() == -16);
    CHECK(rNeg.im.get().get_si() == -16);
    CHECK(tNeg.re.get().get_si() == -16);
    CHECK(tNeg.im.get().get_si() == -16);
}
