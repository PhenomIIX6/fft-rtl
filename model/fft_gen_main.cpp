#include "Generator.hpp"
#include "GeneratorOptions.hpp"
#include "PatternRegistry.hpp"
#include "RandomSignal.hpp"
#include "SawtoothSignal.hpp"
#include "SineSignal.hpp"
#include "SquareSignal.hpp"
#include "TriangleSignal.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    PatternRegistry registry;

    SineSignal sine;
    SquareSignal square;
    TriangleSignal triangle;
    SawtoothSignal sawtooth;
    RandomSignal random;

    registry.Registry("sine", sine);
    registry.Registry("square", square);
    registry.Registry("triangle", triangle);
    registry.Registry("sawtooth", sawtooth);
    registry.Registry("random", random);

    CLI::App app{"FFT-RTL generator"};
    GeneratorOptions options;
    options.addTo(app);

    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError& e) {
        return app.exit(e);
    }

    try {
        generator_options_t config = options.get();

        ISignal& signal = registry.getSignal(config.patternName);
        signal.createSignal(config.signalParams);

        Generator generator(config, signal);
        generator.run();
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
