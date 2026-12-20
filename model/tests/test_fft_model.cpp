#include "doctest.h"
#include "ComplexFactories.hpp"
#include "FftModel.hpp"
#include "TwiddleFactorsRom.hpp"

#include <stdexcept>
#include <vector>

namespace {

std::vector<Complex> makeN4Quadrant(const Format& fmt) {
    std::vector<Complex> quadrant;
    quadrant.emplace_back(
        Fixedpoint("4000", 16, fmt), // 1 + 0i
        Fixedpoint("0000", 16, fmt));
    quadrant.emplace_back(
        Fixedpoint("0000", 16, fmt),
        Fixedpoint("4000", 16, fmt)); // 0 + 1i
    return quadrant;
}

Complex makeComplex(const std::string& re, const std::string& im, const Format& fmt) {
    return Complex(Fixedpoint(re, 16, fmt), Fixedpoint(im, 16, fmt));
}

} // namespace

TEST_CASE("FftModel impulse response N=4") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    input.push_back(makeComplex("4000", "0000", fmt)); // 1
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));

    std::vector<Complex> output = model.transformFrame(input);
    REQUIRE(output.size() == 4);
    for (const Complex& sample : output) {
        CHECK(sample.re.getHexStr() == "4000");
        CHECK(sample.im.getHexStr() == "0000");
    }
}

TEST_CASE("FftModel constant input N=4") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    for (uint32_t i = 0; i < 4; ++i) {
        input.push_back(makeComplex("1000", "0000", fmt)); // 0.25
    }

    std::vector<Complex> output = model.transformFrame(input);
    REQUIRE(output.size() == 4);
    CHECK(output[0].re.getHexStr() == "4000");
    CHECK(output[0].im.getHexStr() == "0000");
    for (uint32_t i = 1; i < 4; ++i) {
        CHECK(output[i].re.getHexStr() == "0000");
        CHECK(output[i].im.getHexStr() == "0000");
    }
}

TEST_CASE("FftModel shift by one N=4") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("4000", "0000", fmt)); // 1
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));

    std::vector<Complex> output = model.transformFrame(input);
    REQUIRE(output.size() == 4);
    CHECK(output[0].re.getHexStr() == "4000");
    CHECK(output[0].im.getHexStr() == "0000");
    CHECK(output[1].re.getHexStr() == "0000");
    CHECK(output[1].im.getHexStr() == "4000");
    CHECK(output[2].re.getHexStr() == "c000");
    CHECK(output[2].im.getHexStr() == "0000");
    CHECK(output[3].re.getHexStr() == "0000");
    CHECK(output[3].im.getHexStr() == "c000");
}

TEST_CASE("FftModel rejects wrong frame size") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    input.push_back(makeComplex("0000", "0000", fmt));
    CHECK_THROWS_AS(model.transformFrame(input), std::invalid_argument);
}
