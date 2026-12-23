#pragma once

#include "IRandomSource.hpp"

#include <cstdint>
#include <random>

class Mt19937Random : public IRandomSource {
public:
    explicit Mt19937Random(uint64_t seedValue = 1);

    void seed(uint64_t seedValue) override;
    double uniform() override;
    double gaussian() override;

private:
    std::mt19937_64 engine;
    std::uniform_real_distribution<double> uniformDist{0.0, 1.0};
    std::normal_distribution<double> normalDist{0.0, 1.0};
};
