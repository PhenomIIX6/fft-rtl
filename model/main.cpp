#include "Generator.hpp"
#include "Options.hpp"
#include "PatternRegistry.hpp"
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

    registry.Registry("sine", sine);
    registry.Registry("square", square);
    registry.Registry("triangle", triangle);
    registry.Registry("sawtooth", sawtooth);

    try {
        Options options(argc, argv);
        const options_t config = options.getOptions(registry);

        Generator generator(config);
        generator.run();
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
