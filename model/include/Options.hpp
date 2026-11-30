#pragma once

#include "CLI11.hpp"
#include "PatternRegistry.hpp"
#include "SignalParams.hpp"

#include <cstdint>
#include <string>
#include <vector>

struct options_t {
    ISignal* signal = nullptr;
    std::uint64_t n = 0;
    std::uint64_t frames = 0;
    std::uint32_t width = 0;
    std::uint32_t intWidth = 0;
    std::string outPath;
};

class Options {
public:
    Options(int argc, char** argv);
    void getOptions(PatternRegistry& patternRegistry);

private:
    void addOptions();
    std::vector<std::string> validate() const;

    CLI::App app;
    int argc;
    char** argv;

    std::string signalName;
    options_t options;
    SignalParams signalParams;

    std::string direction = "rising";
    std::string distribution = "uniform";
};
