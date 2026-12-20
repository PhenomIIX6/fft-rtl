#include "CommonOptions.hpp"

#include <limits>
#include <stdexcept>
#include <string>

namespace {

std::string validatePowerOfTwo(const std::string& value) {
    try {
        size_t pos = 0;
        const uint64_t n = std::stoull(value, &pos);
        if (pos != value.size() || value[0] == '-' || n < 2 || (n & (n - 1)) != 0) {
            return "must be a power of two and >= 2";
        }
    } catch (const std::exception&) {
        return "must be an unsigned integer";
    }
    return "";
}

} // namespace

void CommonOptions::addTo(CLI::App& app) {
    app.add_option("-n,--n", options.n,
                   "FFT length, also the frame length. Power of two, >= 2")
        ->required()
        ->type_name("N")
        ->check(validatePowerOfTwo, "power of two and >= 2")
        ->group("Common options");

    app.add_option("-f,--frames", options.frames,
                   "Number of frames. Each frame contains n samples. >= 1")
        ->required()
        ->type_name("K")
        ->check(CLI::Range(uint64_t{1}, std::numeric_limits<uint64_t>::max()))
        ->group("Common options");

    app.add_option("--width", options.width,
                   "Bits per component. Range: 8..64")
        ->required()
        ->type_name("bits")
        ->check(CLI::Range(8u, 64u))
        ->group("Common options");

    app.add_option("--int-width", options.intWidth,
                   "Integer bits including sign. Range: 1..width-1")
        ->required()
        ->type_name("bits")
        ->check(CLI::Range(1u, 63u))
        ->group("Common options");
}

common_options_t CommonOptions::get() const {
    if (options.intWidth >= options.width) {
        throw std::invalid_argument("--int-width must be less than --width");
    }
    return options;
}
