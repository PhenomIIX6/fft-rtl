#include "Options.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>

Options::Options(int argc, char** argv)
    : app("FFT-RTL generator"), argc(argc), argv(argv) {
    addOptions();
}

void Options::getOptions(PatternRegistry& patternRegistry) {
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
}

void Options::addOptions() {
    app.add_option("-p,--pattern", signalName, "Pattern name")
        ->required();

    app.add_option("-n,--n", options.n, "FFT Length")
        ->required();

    app.add_option("-f,--frames", options.frames, "FFT Frames")
        ->required();

    app.add_option("--width", options.width, "Bits per component")
        ->required()
        ->check(CLI::Range(8u, 64u));

    app.add_option("--int-width", options.intWidth,
                   "Integer bits including sign")
        ->required()
        ->check(CLI::Range(1u, 63u));

    app.add_option("-o,--output", options.outPath, "Output file")
        ->required();

    app.add_option("--freq", signalParams.freq, "Cycles per sample")
        ->default_val(0.1)
        ->check(CLI::Range(0.0, 0.5));

    app.add_option("--amp", signalParams.amp,
                   "Amplitude, fraction of full scale")
        ->default_val(0.5)
        ->check(CLI::Range(0.0, 1.0));

    app.add_option("--phase", signalParams.phase, "Initial phase, radians")
        ->default_val(0.0);

    app.add_option("--offset", signalParams.offset,
                   "DC offset, fixed-point units")
        ->default_val(0.0);

    app.add_option("--duty", signalParams.duty, "Square wave duty cycle")
        ->default_val(0.5)
        ->check(CLI::Range(0.0, 1.0));

    app.add_option("--direction", direction, "Sawtooth direction")
        ->default_val("rising")
        ->check(CLI::IsMember({"rising", "falling"}));

    app.add_option("--level", signalParams.level,
                   "Constant level, fixed-point units")
        ->default_val(0.0);

    app.add_option("--distribution", distribution, "Noise distribution")
        ->default_val("uniform")
        ->check(CLI::IsMember({"uniform", "gaussian"}));

    app.add_option("--scale", signalParams.scale,
                   "Noise scale, fraction of full scale")
        ->default_val(0.5)
        ->check(CLI::NonNegativeNumber);

    app.add_option("--mean", signalParams.mean,
                   "Noise mean, fixed-point units")
        ->default_val(0.0);

    app.add_option("--seed", signalParams.seed, "Random seed")
        ->default_val(1);
}
