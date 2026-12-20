#pragma once

#include "HexWriter.hpp"
#include "ISignal.hpp"
#include "OptionsData.hpp"
#include "Quantizer.hpp"

class Generator {
public:
    Generator(const generator_options_t& config, ISignal& signal);
    void run();
private:
    ISignal& signal;
    Quantizer quantizer;
    HexWriter writer;
    uint64_t n;
    uint64_t frames;
};
