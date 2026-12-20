#include "doctest.h"

#include "Generator.hpp"
#include "OptionsData.hpp"
#include "ISignal.hpp"

#include <cstdio>
#include <fstream>
#include <string>

namespace {
    class RampSignal : public ISignal {
        public:
        void createSignal(const SignalParams&) override { index = 0; }

        Sample next() override {
            double values[] = {0.0, 1.0, -1.0, 0.5};
            return Sample{values[index++ % 4], 0.0};
        }

        private:
            uint64_t index = 0;
        };

        class ComplexSignal : public ISignal {
        public:
            void createSignal(const SignalParams&) override {}
            Sample next() override { return Sample{0.5, -0.5}; }
    };
}

TEST_CASE("Generator Q2.14") {
    const char* path = "generator_test.hex";

    RampSignal signal;
    generator_options_t config;
    config.common.n = 4;
    config.common.frames = 1;
    config.common.width = 16;
    config.common.intWidth = 2;
    config.outPath = path;

    {
        Generator generator(config, signal);
        generator.run();
    }

    std::ifstream file(path);
    REQUIRE(file.is_open());

    std::string line;

    std::getline(file, line);
    CHECK(line == "0000 0000");
    std::getline(file, line);
    CHECK(line == "4000 0000");
    std::getline(file, line);
    CHECK(line == "c000 0000");
    std::getline(file, line);
    CHECK(line == "2000 0000");

    std::remove(path);
}
