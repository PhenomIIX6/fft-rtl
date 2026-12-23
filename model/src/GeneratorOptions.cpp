#include "GeneratorOptions.hpp"

void GeneratorOptions::addTo(CLI::App& app) {
    common.addTo(app);

    app.add_option("-p,--pattern", signalName,
                   "Signal pattern. Available: sine, square, triangle, sawtooth, random")
        ->required()
        ->type_name("name")
        ->group("Common options");

    app.add_option("-o,--output", outPath,
                   "Output hex file. Existing file is overwritten")
        ->required()
        ->type_name("FILE")
        ->group("Common options");

    app.add_option("--freq", signalParams.freq,
                   "Frequency, cycles per sample. Range: [0, 0.5)")
        ->default_val(0.1)
        ->capture_default_str()
        ->type_name("F")
        ->check(CLI::Range(0.0, 0.5))
        ->group("Signal options");

    app.add_option("--amp", signalParams.amp,
                   "Amplitude, fraction of full scale. Range: (0, 1]")
        ->default_val(0.5)
        ->capture_default_str()
        ->type_name("A")
        ->check(CLI::Range(0.0, 1.0))
        ->group("Signal options");

    app.add_option("--phase", signalParams.phase,
                   "Initial phase, radians")
        ->default_val(0.0)
        ->capture_default_str()
        ->type_name("rad")
        ->group("Signal options");

    app.add_option("--offset", signalParams.offset,
                   "DC offset, fixed-point units")
        ->default_val(0.0)
        ->capture_default_str()
        ->type_name("value")
        ->group("Signal options");

    app.add_option("--duty", signalParams.duty,
                   "Square wave duty cycle. Range: (0, 1)")
        ->default_val(0.5)
        ->capture_default_str()
        ->type_name("D")
        ->check(CLI::Range(0.0, 1.0))
        ->group("Signal options");

    app.add_option("--direction", direction,
                   "Sawtooth direction. Values: rising, falling")
        ->default_val("rising")
        ->capture_default_str()
        ->type_name("value")
        ->check(CLI::IsMember({"rising", "falling"}))
        ->group("Signal options");

    app.add_option("--level", signalParams.level,
                   "Constant level, fixed-point units")
        ->default_val(0.0)
        ->capture_default_str()
        ->type_name("value")
        ->group("Signal options");

    app.add_option("--distribution", distribution,
                   "Noise distribution. Values: uniform, gaussian")
        ->default_val("uniform")
        ->capture_default_str()
        ->type_name("name")
        ->check(CLI::IsMember({"uniform", "gaussian"}))
        ->group("Signal options");

    app.add_option("--scale", signalParams.scale,
                   "Noise scale, fraction of full scale. Range: >= 0")
        ->default_val(0.5)
        ->capture_default_str()
        ->type_name("S")
        ->check(CLI::NonNegativeNumber)
        ->group("Signal options");

    app.add_option("--mean", signalParams.mean,
                   "Noise mean, fixed-point units")
        ->default_val(0.0)
        ->capture_default_str()
        ->type_name("value")
        ->group("Signal options");

    app.add_option("--seed", signalParams.seed,
                   "Random seed, unsigned 64-bit")
        ->default_val(1)
        ->capture_default_str()
        ->type_name("S")
        ->group("Signal options");
}

generator_options_t GeneratorOptions::get() const {
    generator_options_t result;
    result.common = common.get();
    result.patternName = signalName;
    result.signalParams = signalParams;
    result.signalParams.n = result.common.n;
    result.signalParams.frames = result.common.frames;
    result.signalParams.width = result.common.width;
    result.signalParams.intWidth = result.common.intWidth;
    result.signalParams.falling = (direction == "falling");
    result.signalParams.distribution = (distribution == "gaussian")
                                        ? Distribution::Gaussian
                                        : Distribution::Uniform;
    result.outPath = outPath;
    return result;
}
