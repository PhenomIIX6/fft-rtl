#include "doctest.h"

#include "SawtoothSignal.hpp"
#include "SineSignal.hpp"
#include "SquareSignal.hpp"
#include "TriangleSignal.hpp"

namespace {

const double kPeak = 1.99993896484375; // Q2.14

SignalParams params() {
    SignalParams p;
    p.width = 16;
    p.intWidth = 2;
    p.freq = 0.25;
    p.amp = 1.0;
    p.phase = 0.0;
    p.offset = 0.0;
    p.duty = 0.5;
    return p;
}

void checkWave(ISignal& signal, const double* expected, int count) {
    for (int i = 0; i < count; ++i) {
        Sample sample = signal.next();
        CHECK(sample.re == doctest::Approx(expected[i]).epsilon(1e-12));
    }
}

}

TEST_CASE("SineSignal: freq 0.25") {
    SineSignal signal;
    signal.createSignal(params());

    const double expected[] = {0.0, kPeak, 0.0, -kPeak};
    checkWave(signal, expected, 4);
}

TEST_CASE("SquareSignal: freq 0.25, duty 0.5") {
    SquareSignal signal;
    signal.createSignal(params());

    const double expected[] = {-kPeak, -kPeak, kPeak, kPeak};
    checkWave(signal, expected, 4);
}

TEST_CASE("TriangleSignal: freq 0.25") {
    TriangleSignal signal;
    signal.createSignal(params());

    const double expected[] = {-kPeak, 0.0, kPeak, 0.0};
    checkWave(signal, expected, 4);
}

TEST_CASE("SawtoothSignal: freq 0.25, rising") {
    SawtoothSignal signal;
    signal.createSignal(params());

    const double expected[] = {-kPeak, -0.5 * kPeak, 0.0, 0.5 * kPeak};
    checkWave(signal, expected, 4);
}

TEST_CASE("SawtoothSignal: freq 0.25, falling") {
    SignalParams p = params();
    p.falling = true;

    SawtoothSignal signal;
    signal.createSignal(p);

    const double expected[] = {kPeak, 0.5 * kPeak, 0.0, -0.5 * kPeak};
    checkWave(signal, expected, 4);
}
