#pragma once

#include "CLI11.hpp"
#include "OptionsData.hpp"
#include "PatternRegistry.hpp"
#include "SignalParams.hpp"

#include <string>

class Options {
public:
    Options(int argc, char** argv);
    options_t getOptions(PatternRegistry& patternRegistry);

private:
    void addOptions();

    CLI::App app;
    int argc;
    char** argv;

    std::string signalName;
    options_t options;
    SignalParams signalParams;

    std::string direction = "rising";
    std::string distribution = "uniform";
};
