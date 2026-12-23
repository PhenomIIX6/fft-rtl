#pragma once

#include "IRandomSource.hpp"
#include "ISignal.hpp"
#include "SignalParams.hpp"

#include <memory>

class RandomSignal : public ISignal {
public:
    RandomSignal();
    explicit RandomSignal(IRandomSource& source);

    void createSignal(const SignalParams& params) override;
    Sample next() override;

private:
    double nextValue();

    std::unique_ptr<IRandomSource> ownedSource;
    IRandomSource* source = nullptr;

    Distribution distribution = Distribution::Uniform;
    double scale = 0.5;
    double mean = 0.0;
    double peak = 0.0;
};
