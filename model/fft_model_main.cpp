#include "ComplexFactories.hpp"
#include "FftModel.hpp"
#include "HexSampleReader.hpp"
#include "HexSampleWriter.hpp"
#include "IComplexFactory.hpp"
#include "ModelOptions.hpp"
#include "TwiddleFactorsRom.hpp"
#include "TwiddleRomFile.hpp"

#include <exception>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    CLI::App app{"FFT-RTL model"};
    ModelOptions options;
    options.addTo(app);

    std::string outputPath;
    app.add_option("-o,--output", outputPath,
                   "Output hex file. Existing file is overwritten")
        ->required()
        ->type_name("FILE")
        ->group("Model options");

    try {
        app.parse(argc, argv);
    } catch (const CLI::ParseError& e) {
        return app.exit(e);
    }

    try {
        const model_options_t config = options.get();
        const Format format{config.common.width, config.common.intWidth};
        const uint32_t n = static_cast<uint32_t>(config.common.n);

        TwiddleRomFile twiddleFile(config.twiddleFile, n, format);
        TwiddleFactorsRom twiddles(twiddleFile.entries(), n);

        std::unique_ptr<IComplexFactory> factory;
        if (config.truncate) {
            factory = std::make_unique<TruncatingComplexFactory>(
                format, config.saturation, config.radixOutScale);
        } else {
            factory = std::make_unique<RoundingComplexFactory>(
                format, config.saturation, config.radixOutScale);
        }

        HexSampleReader reader(config.inputPath, format);
        const Frames frames = reader.read(config.common.frames, n);

        HexSampleWriter writer(outputPath);
        FftModel model(n, *factory, twiddles);

        for (uint64_t frame = 0; frame < frames.size(); ++frame) {
            model.startFrame(frames[frame]);
            while (model.next()) {}

            for (const Complex& sample : model.result()) {
                writer.write(sample);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
