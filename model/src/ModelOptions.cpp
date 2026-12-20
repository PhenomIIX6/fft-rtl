#include "ModelOptions.hpp"

#include <string>

namespace {

std::string validateModelN(const std::string& value) {
    try {
        size_t pos = 0;
        const uint64_t n = std::stoull(value, &pos);
        if (pos != value.size() || value[0] == '-' || n < 8) {
            return "must be >= 8 for model";
        }
    } catch (const std::exception&) {
        return "must be an unsigned integer";
    }
    return "";
}

} // namespace

void ModelOptions::addTo(CLI::App& app) {
    common.addTo(app);
    app.get_option("--n")->check(validateModelN, "N >= 8");

    app.add_option("-i,--input", inputPath,
                   "Input hex file with samples")
        ->required()
        ->type_name("FILE")
        ->group("Model options");

    app.add_option("--twiddle-file", twiddleFile,
                   "Twiddle factors ROM init file")
        ->required()
        ->type_name("FILE")
        ->group("Model options");

    app.add_flag("--truncate", truncate,
                 "Truncate fractional bits instead of rounding")
        ->group("Model options");

    app.add_flag("--no-saturation", noSaturation,
                 "Disable saturation after butterfly")
        ->group("Model options");

    app.add_option("--radix-out-scale", radixOutScale,
                   "Right shift after butterfly. >= 0")
        ->default_val(1)
        ->capture_default_str()
        ->type_name("N")
        ->check(CLI::NonNegativeNumber)
        ->group("Model options");
}

model_options_t ModelOptions::get() const {
    model_options_t result;
    result.common = common.get();
    result.inputPath = inputPath;
    result.twiddleFile = twiddleFile;
    result.truncate = truncate;
    result.saturation = !noSaturation;
    result.radixOutScale = radixOutScale;
    return result;
}
