#include "ComplexFactories.hpp"
#include "FftModel.hpp"
#include "HexSampleReader.hpp"
#include "IComplexFactory.hpp"
#include "ReportWriter.hpp"
#include "TwiddleFactorsRom.hpp"
#include "TwiddleRomFile.hpp"
#include "Verifier.hpp"
#include "VerifierOptions.hpp"
#include "VerilatorSampleSource.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    CLI::App app{"FFT-RTL verifier"};
    VerifierOptions options;
    options.addTo(app);

    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError& e) {
        return app.exit(e);
    }

    try {
        const verify_options_t config = options.get();

        if (config.verifier.metrics) {
            throw std::runtime_error("metrics are not implemented yet");
        }
        if (config.verifier.simulator != "verilator") {
            throw std::runtime_error(
                "simulator is not supported yet: " + config.verifier.simulator);
        }

        const Format format{config.model.common.width, config.model.common.intWidth};
        const uint32_t n = static_cast<uint32_t>(config.model.common.n);

        TwiddleRomFile twiddleFile(config.model.twiddleFile, n, format);
        TwiddleFactorsRom twiddles(twiddleFile.entries(), n);

        std::unique_ptr<IComplexFactory> factory;
        if (config.model.truncate) {
            factory = std::make_unique<TruncatingComplexFactory>(
                format, config.model.saturation, config.model.radixOutScale);
        } else {
            factory = std::make_unique<RoundingComplexFactory>(
                format, config.model.saturation, config.model.radixOutScale);
        }

        HexSampleReader reader(config.model.inputPath, format);
        const Frames frames = reader.read(config.model.common.frames, n);

        FftModel model(n, *factory, twiddles);
        VerilatorSampleSource rtl(
            config.model,
            std::chrono::seconds(config.verifier.timeoutSeconds),
            config.verifier.vcdPath);

        TextReportWriter report(config.verifier.reportPath, format);
        Verifier verifier(model, rtl, report, format);

        for (uint64_t frame = 0; frame < frames.size(); ++frame) {
            model.startFrame(frames[frame]);
            rtl.startFrame(frames[frame]);
            verifier.verifyFrame(frame);
        }

        const VerificationSummary summary = verifier.finish();

        if (summary.mismatches == 0 &&
            summary.missingEvents == 0 &&
            summary.extraEvents == 0) {
            std::cout << "PASS\n"
                      << "  frames:     " << summary.frames << '\n'
                      << "  butterflies:" << summary.butterfliesChecked << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
