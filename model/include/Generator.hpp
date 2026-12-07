#pragma once

#include "HexWriter.hpp"
#include "OptionsData.hpp"
#include "Quantizer.hpp"

class Generator {
public:
    explicit Generator(const options_t& config);
    void run();
private:
    ISignal& signal;
    Quantizer quantizer;
    HexWriter writer;
    uint64_t n;
    uint64_t frames;
};
