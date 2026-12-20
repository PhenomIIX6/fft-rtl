#include "doctest.h"

#include "CommonOptions.hpp"
#include "GeneratorOptions.hpp"
#include "ModelOptions.hpp"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void parse(CLI::App& app, std::vector<std::string> args) {
    std::reverse(args.begin(), args.end());
    app.parse(args);
}

std::vector<std::string> baseArgs(uint64_t n = 16) {
    return {
        "--n", std::to_string(n),
        "--frames", "2",
        "--width", "16",
        "--int-width", "2"
    };
}

} // namespace

TEST_CASE("CommonOptions parses common flags") {
    CLI::App app;
    CommonOptions options;
    options.addTo(app);

    parse(app, baseArgs());

    common_options_t config = options.get();
    CHECK(config.n == 16);
    CHECK(config.frames == 2);
    CHECK(config.width == 16);
    CHECK(config.intWidth == 2);
}

TEST_CASE("CommonOptions rejects invalid values") {
    {
        CLI::App app;
        CommonOptions options;
        options.addTo(app);
        CHECK_THROWS_AS(parse(app, baseArgs(12)), CLI::ValidationError);
    }
    {
        CLI::App app;
        CommonOptions options;
        options.addTo(app);
        parse(app, {
            "--n", "16",
            "--frames", "1",
            "--width", "16",
            "--int-width", "16"
        });
        CHECK_THROWS_AS(options.get(), std::invalid_argument);
    }
}

TEST_CASE("GeneratorOptions parses generator flags") {
    CLI::App app;
    GeneratorOptions options;
    options.addTo(app);

    std::vector<std::string> args = baseArgs();
    args.insert(args.end(), {
        "--pattern", "sine",
        "--freq", "0.25",
        "--amp", "0.75",
        "--phase", "0.5",
        "--offset", "0.1",
        "--seed", "42",
        "-o", "out.hex"
    });
    parse(app, args);

    generator_options_t config = options.get();
    CHECK(config.patternName == "sine");
    CHECK(config.outPath == "out.hex");
    CHECK(config.signalParams.n == 16);
    CHECK(config.signalParams.frames == 2);
    CHECK(config.signalParams.width == 16);
    CHECK(config.signalParams.intWidth == 2);
    CHECK(config.signalParams.freq == doctest::Approx(0.25));
    CHECK(config.signalParams.amp == doctest::Approx(0.75));
    CHECK(config.signalParams.phase == doctest::Approx(0.5));
    CHECK(config.signalParams.offset == doctest::Approx(0.1));
    CHECK(config.signalParams.seed == 42);
}

TEST_CASE("ModelOptions defaults") {
    CLI::App app;
    ModelOptions options;
    options.addTo(app);

    std::vector<std::string> args = baseArgs();
    args.insert(args.end(), {
        "--input", "input.hex",
        "--twiddle-file", "twiddle.bin"
    });
    parse(app, args);

    model_options_t config = options.get();
    CHECK(config.common.n == 16);
    CHECK(config.common.frames == 2);
    CHECK(config.common.width == 16);
    CHECK(config.common.intWidth == 2);
    CHECK(config.inputPath == "input.hex");
    CHECK(config.twiddleFile == "twiddle.bin");
    CHECK(config.truncate == false);
    CHECK(config.saturation == true);
    CHECK(config.radixOutScale == 1);
}

TEST_CASE("ModelOptions flags") {
    CLI::App app;
    ModelOptions options;
    options.addTo(app);

    std::vector<std::string> args = baseArgs();
    args.insert(args.end(), {
        "--input", "input.hex",
        "--twiddle-file", "twiddle.bin",
        "--truncate",
        "--no-saturation",
        "--radix-out-scale", "3"
    });
    parse(app, args);

    model_options_t config = options.get();
    CHECK(config.truncate == true);
    CHECK(config.saturation == false);
    CHECK(config.radixOutScale == 3);
}

TEST_CASE("ModelOptions requires N >= 8") {
    CLI::App app;
    ModelOptions options;
    options.addTo(app);

    std::vector<std::string> args = baseArgs(4);
    args.insert(args.end(), {
        "--input", "input.hex",
        "--twiddle-file", "twiddle.bin"
    });
    CHECK_THROWS_AS(parse(app, args), CLI::ValidationError);
}
