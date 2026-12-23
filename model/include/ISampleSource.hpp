#pragma once

#include "ButterflyEvent.hpp"

#include <optional>
#include <vector>

class ISampleSource {
public:
    virtual ~ISampleSource() = default;

    virtual void startFrame(const std::vector<Complex>& frame) = 0;
    virtual std::optional<ButterflyEvent> next() = 0;
};
