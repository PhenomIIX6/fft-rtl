#pragma once

#include "ISignal.hpp"

#include <string>
#include <unordered_map>

class PatternRegistry {
public:
    void Registry(const std::string& patternName, ISignal& signal);
    ISignal& getSignal(const std::string& patternName);

private:
    std::unordered_map<std::string, ISignal*> nameToPattern;
};
