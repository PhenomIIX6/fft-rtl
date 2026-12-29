#pragma once

#include "ISampleSource.hpp"
#include "ModelOptions.hpp"

#include <chrono>
#include <memory>
#include <string>
#include <vector>

class VerilatorSampleSource : public ISampleSource {
public:
    VerilatorSampleSource(
        const model_options_t& modelOptions,
        std::chrono::seconds timeout,
        const std::string& vcdPath = {});

    ~VerilatorSampleSource() override;

    void startFrame(const std::vector<Complex>& frame) override;

    std::optional<ButterflyEvent> next() override;

private:
    class Impl;
    std::unique_ptr<Impl> impl;
};
