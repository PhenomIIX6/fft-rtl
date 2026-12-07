#include "Generator.hpp"

#include <stdexcept>

namespace {
ISignal& requireSignal(ISignal* signal) {
    if (signal == nullptr) {
        throw std::invalid_argument("Generator: signal is null");
    }
    return *signal;
}
}

Generator::Generator(const options_t& config)
    : signal(requireSignal(config.signal)),
      quantizer(config.width, config.intWidth),
      writer(config.outPath, config.width),
      n(config.n),
      frames(config.frames) {}

void Generator::run() {
    uint64_t total = frames * n;
    for (size_t i = 0; i < total; ++i) {
        Sample sample = signal.next();
        writer.write(quantizer.toCode(sample.re), quantizer.toCode(sample.im));
    }
}
