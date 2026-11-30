#include "doctest.h"

#include "PatternRegistry.hpp"

namespace {
    class SineLike : public ISignal {
    public:
        void createSignal(const SignalParams&) override {}
        double next() override { return 0.0; }
    };

    class SquareLike : public ISignal {
    public:
        void createSignal(const SignalParams&) override {}
        double next() override { return 0.0; }
    };
}

TEST_CASE("PatternRegistry") {
    PatternRegistry registry;
    SineLike sine;
    SquareLike square;

    registry.Registry("sine", sine);
    registry.Registry("square", square);

    CHECK(dynamic_cast<SineLike*>(&registry.getSignal("sine")) != nullptr);
    CHECK(dynamic_cast<SineLike*>(&registry.getSignal("square")) == nullptr);
    CHECK(dynamic_cast<SquareLike*>(&registry.getSignal("square")) != nullptr);
}
