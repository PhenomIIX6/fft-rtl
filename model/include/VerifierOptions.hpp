#pragma once

#include "CLI11.hpp"
#include "ModelOptions.hpp"
#include "OptionsData.hpp"

#include <string>

class VerifierOptions {
public:
    void addTo(CLI::App& app);
    verify_options_t get() const;

private:
    ModelOptions modelOptions;
    bool metrics = false;
    std::string simulator = "verilator";
    std::string reportPath = "verify_report.json";
    std::string vcdPath;
    uint32_t timeoutSeconds = 600;
};
