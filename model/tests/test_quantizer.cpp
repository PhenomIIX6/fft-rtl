#include "doctest.h"

#include "Quantizer.hpp"

TEST_CASE("Quantizer: Q2.14") {
    Quantizer q(16, 2);

    CHECK(q.toCode(0.0) == 0);
    CHECK(q.toCode(1.0) == 16384);
    CHECK(q.toCode(1.99993896484375) == 32767);
    CHECK(q.toCode(-2.0) == -32768);
}

TEST_CASE("Quantizer: round to nearest even") {
    Quantizer q(16, 2);

    CHECK(q.toCode(0.5 / 16384.0) == 0);
    CHECK(q.toCode(1.5 / 16384.0) == 2);
    CHECK(q.toCode(2.5 / 16384.0) == 2);
}

TEST_CASE("Quantizer: Q1.15") {
    Quantizer q(16, 1);

    CHECK(q.toCode(0.5) == 16384);
    CHECK(q.toCode(-1.0) == -32768);
}
