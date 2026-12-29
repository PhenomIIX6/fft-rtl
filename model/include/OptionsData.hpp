#pragma once

#include "SignalParams.hpp"

#include <cstdint>
#include <string>

struct common_options_t {
    uint64_t n = 0;
    uint64_t frames = 0;
    uint32_t width = 0;
    uint32_t intWidth = 0;
};

struct generator_options_t {
    common_options_t common;
    std::string patternName;
    SignalParams signalParams;
    std::string outPath;
};

struct model_options_t {
    common_options_t common;
    std::string inputPath;
    std::string twiddleFile;
    bool truncate = false;
    bool saturation = true;
    uint64_t radixOutScale = 1;
};

struct verifier_options_t {
    bool metrics = false;
    std::string simulator = "verilator";
    std::string reportPath = "verify_report.json";
    std::string vcdPath;
    uint32_t timeoutSeconds = 600;
};

struct verify_options_t {
    model_options_t model;
    verifier_options_t verifier;
};
