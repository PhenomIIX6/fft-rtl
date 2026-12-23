#include "Mt19937Random.hpp"

Mt19937Random::Mt19937Random(uint64_t seedValue) : engine(seedValue) {}

void Mt19937Random::seed(uint64_t seedValue) {
    engine.seed(seedValue);
    uniformDist.reset();
    normalDist.reset();
}

double Mt19937Random::uniform() {
    return uniformDist(engine);
}

double Mt19937Random::gaussian() {
    return normalDist(engine);
}
