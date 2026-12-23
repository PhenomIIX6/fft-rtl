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

std::vector<Complex> runFrame(FftModel& model, const std::vector<Complex>& input) {
    model.startFrame(input);
    while (model.next()) {}
    return model.result();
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

    std::vector<Complex> output = runFrame(model, input);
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

    std::vector<Complex> output = runFrame(model, input);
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

    std::vector<Complex> output = runFrame(model, input);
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

TEST_CASE("FftModel yields one event per butterfly") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    input.push_back(makeComplex("4000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));
    input.push_back(makeComplex("0000", "0000", fmt));

    model.startFrame(input);
    uint32_t events = 0;
    while (auto event = model.next()) {
        CHECK(event->frame == 0);
        CHECK(event->cycle == 0);
        ++events;
    }
    CHECK(events == 4); // (N/2) * log2(N) = 2 * 2
    CHECK(model.result().size() == 4);
}

TEST_CASE("FftModel rejects wrong input size") {
    const Format fmt {16, 2};
    const TwiddleFactorsRom twiddles(makeN4Quadrant(fmt), 4);
    TruncatingComplexFactory factory(fmt, false, 0);
    FftModel model(4, factory, twiddles);

    std::vector<Complex> input;
    input.push_back(makeComplex("0000", "0000", fmt));
    CHECK_THROWS_AS(model.startFrame(input), std::invalid_argument);
}
