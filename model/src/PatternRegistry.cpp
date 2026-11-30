#include "PatternRegistry.hpp"

void PatternRegistry::Registry(const std::string& patternName, ISignal& signal) {
    nameToPattern[patternName] = &signal;
}

ISignal& PatternRegistry::getSignal(const std::string& patternName) {
    return *nameToPattern.at(patternName);
}
