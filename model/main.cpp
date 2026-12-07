#include "Generator.hpp"
#include "Options.hpp"
#include "PatternRegistry.hpp"
#include "SineSignal.hpp"

#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    PatternRegistry registry;
    SineSignal sine;
    registry.Registry("sine", sine);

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
