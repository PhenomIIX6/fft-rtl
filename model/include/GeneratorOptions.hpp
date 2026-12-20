#pragma once

#include "CLI11.hpp"
#include "CommonOptions.hpp"
#include "OptionsData.hpp"
#include "SignalParams.hpp"

#include <string>

class GeneratorOptions {
public:
    void addTo(CLI::App& app);
    generator_options_t get() const;

private:
    CommonOptions common;
    std::string signalName;
    SignalParams signalParams;
    std::string outPath;
    std::string direction = "rising";
    std::string distribution = "uniform";
};
