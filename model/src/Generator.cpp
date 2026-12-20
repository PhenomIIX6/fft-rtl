#include "Generator.hpp"

Generator::Generator(const generator_options_t& config, ISignal& signal)
    : signal(signal),
      quantizer(config.common.width, config.common.intWidth),
      writer(config.outPath, config.common.width),
      n(config.common.n),
      frames(config.common.frames) {}

void Generator::run() {
    uint64_t total = frames * n;
    for (size_t i = 0; i < total; ++i) {
        Sample sample = signal.next();
        writer.write(quantizer.toCode(sample.re), quantizer.toCode(sample.im));
    }
}
