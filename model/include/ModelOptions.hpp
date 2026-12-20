#pragma once

#include "CLI11.hpp"
#include "CommonOptions.hpp"
#include "OptionsData.hpp"

#include <string>

class ModelOptions {
public:
    void addTo(CLI::App& app);
    model_options_t get() const;

private:
    CommonOptions common;
    std::string inputPath;
    std::string twiddleFile;
    bool truncate = false;
    bool noSaturation = false;
    uint64_t radixOutScale = 1;
};
