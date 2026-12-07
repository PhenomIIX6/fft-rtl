#include "PatternRegistry.hpp"

#include <stdexcept>

void PatternRegistry::Registry(const std::string& patternName, ISignal& signal) {
    nameToPattern[patternName] = &signal;
}

ISignal& PatternRegistry::getSignal(const std::string& patternName) {
    auto it = nameToPattern.find(patternName);
    if (it == nameToPattern.end()) {
        throw std::runtime_error("unknown pattern: " + patternName);
    }
    return *it->second;
}
