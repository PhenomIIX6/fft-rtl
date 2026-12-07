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
    options_t config;
    config.signal = &signal;
    config.n = 4;
    config.frames = 1;
    config.width = 16;
    config.intWidth = 2;
    config.outPath = path;

    {
        Generator generator(config);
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

TEST_CASE("Generator writes imaginary part") {
    char* path = "generator_complex_test.hex";

    ComplexSignal signal;
    options_t config;
    config.signal = &signal;
    config.n = 2;
    config.frames = 1;
    config.width = 16;
    config.intWidth = 2;
    config.outPath = path;

    {
        Generator generator(config);
        generator.run();
    }

    std::ifstream file(path);
    REQUIRE(file.is_open());

    std::string line;

    std::getline(file, line);
    CHECK(line == "2000 e000");
    std::getline(file, line);
    CHECK(line == "2000 e000");

    std::remove(path);
}
