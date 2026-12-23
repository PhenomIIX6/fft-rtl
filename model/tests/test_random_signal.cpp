#include "doctest.h"

#include "IRandomSource.hpp"
#include "RandomSignal.hpp"

#include <vector>

namespace {

class FakeRandomSource : public IRandomSource {
public:
    FakeRandomSource(std::vector<double> uniformValues,
                     std::vector<double> gaussianValues)
        : uniformValues(std::move(uniformValues)),
          gaussianValues(std::move(gaussianValues)) {}

    void seed(uint64_t seedValue) override { usedSeed = seedValue; }

    double uniform() override { return uniformValues[uniformIndex++]; }
    double gaussian() override { return gaussianValues[gaussianIndex++]; }

    uint64_t usedSeed = 0;

private:
    std::vector<double> uniformValues;
    std::vector<double> gaussianValues;
    size_t uniformIndex = 0;
    size_t gaussianIndex = 0;
};

SignalParams baseParams() {
    SignalParams params;
    params.width = 16;
    params.intWidth = 2;
    params.seed = 42;
    return params;
}

const double kPeak = 1.99993896484375; // Q2.14

} // namespace

TEST_CASE("RandomSignal uniform distribution") {
    FakeRandomSource source({0.25, 0.75, 0.5, 0.0}, {});
    RandomSignal signal(source);

    SignalParams params = baseParams();
    params.distribution = Distribution::Uniform;
    params.scale = 0.5;
    params.mean = 0.125;
    signal.createSignal(params);

    CHECK(source.usedSeed == 42);

    Sample first = signal.next();
    CHECK(first.re == doctest::Approx(0.125 - 0.25 * kPeak).epsilon(1e-12));
    CHECK(first.im == doctest::Approx(0.125 + 0.25 * kPeak).epsilon(1e-12));

    Sample second = signal.next();
    CHECK(second.re == doctest::Approx(0.125).epsilon(1e-12));
    CHECK(second.im == doctest::Approx(0.125 - 0.5 * kPeak).epsilon(1e-12));
}

TEST_CASE("RandomSignal gaussian distribution") {
    FakeRandomSource source({}, {1.0, -1.0});
    RandomSignal signal(source);

    SignalParams params = baseParams();
    params.distribution = Distribution::Gaussian;
    params.scale = 0.25;
    params.mean = -0.5;
    signal.createSignal(params);

    CHECK(source.usedSeed == 42);

    Sample sample = signal.next();
    CHECK(sample.re == doctest::Approx(-0.5 + 0.25 * kPeak).epsilon(1e-12));
    CHECK(sample.im == doctest::Approx(-0.5 - 0.25 * kPeak).epsilon(1e-12));
}

TEST_CASE("RandomSignal is reproducible with the same seed") {
    SignalParams params = baseParams();

    RandomSignal firstSignal;
    RandomSignal secondSignal;

    firstSignal.createSignal(params);
    secondSignal.createSignal(params);

    for (int i = 0; i < 8; ++i) {
        Sample first = firstSignal.next();
        Sample second = secondSignal.next();
        CHECK(first.re == second.re);
        CHECK(first.im == second.im);
    }
}
