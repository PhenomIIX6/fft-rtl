#pragma once

#include "CLI11.hpp"
#include "OptionsData.hpp"

class CommonOptions {
public:
    void addTo(CLI::App& app);
    common_options_t get() const;

private:
    common_options_t options;
};
