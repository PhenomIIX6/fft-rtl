#include "RandomSignal.hpp"

#include "Mt19937Random.hpp"

#include <cmath>

RandomSignal::RandomSignal()
    : ownedSource(std::make_unique<Mt19937Random>()),
      source(ownedSource.get()) {}

RandomSignal::RandomSignal(IRandomSource& source)
    : source(&source) {}

void RandomSignal::createSignal(const SignalParams& params) {
    distribution = params.distribution;
    scale = params.scale;
    mean = params.mean;

    const int fracWidth = static_cast<int>(params.width) -
                          static_cast<int>(params.intWidth);
    peak = (1.0 - std::pow(2.0, -fracWidth))
         + (std::pow(2.0, params.intWidth - 1) - 1.0);

    source->seed(params.seed);
}

double RandomSignal::nextValue() {
    const double spread = scale * peak;
    if (distribution == Distribution::Gaussian) {
        return mean + source->gaussian() * spread;
    }
    return mean + (2.0 * source->uniform() - 1.0) * spread;
}

Sample RandomSignal::next() {
    const double re = nextValue();
    const double im = nextValue();
    return Sample{re, im};
}
