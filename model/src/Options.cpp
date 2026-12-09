#include "Options.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

Options::Options(int argc, char** argv)
    : app("FFT-RTL generator"), argc(argc), argv(argv) {
    addOptions();

    app.footer(
        "Examples:\n"
        "  fft-gen --pattern sine --n 512 --frames 1 --width 16 --int-width 2 \\\n"
        "          --freq 0.1 --amp 0.5 --phase 0 --offset 0 -o sine.hex\n"
        "  fft-gen --pattern sine --n 8 --frames 1 --width 16 --int-width 2 \\\n"
        "          --freq 0.125 --amp 1 --phase 0 --offset 0 -o sine.hex\n");
}

options_t Options::getOptions(PatternRegistry& patternRegistry) {
    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError& e) {
        std::exit(app.exit(e));
    }

    signalParams.n = options.n;
    signalParams.frames = options.frames;
    signalParams.width = options.width;
    signalParams.intWidth = options.intWidth;
    signalParams.falling = (direction == "falling");
    signalParams.distribution = (distribution == "gaussian")
                                    ? Distribution::Gaussian
                                    : Distribution::Uniform;

    ISignal& signal = patternRegistry.getSignal(signalName);
    signal.createSignal(signalParams);

    options.signal = &signal;

    return options;
}

void Options::addOptions() {
    app.add_option("-p,--pattern", signalName,
                   "Signal pattern. Available: sine, square, triangle, sawtooth")
        ->required()
        ->type_name("name")
        ->group("Common options");

    app.add_option("-n,--n", options.n,
                   "FFT length, also the frame length. Power of two, >= 2")
        ->required()
        ->type_name("N")
        ->group("Common options");

    app.add_option("-f,--frames", options.frames,
                   "Number of frames. Each frame contains n samples. >= 1")
        ->required()
        ->type_name("K")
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

    app.add_option("-o,--output", options.outPath,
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
