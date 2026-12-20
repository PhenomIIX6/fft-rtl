#pragma once

#include "Complex.hpp"

#include <fstream>
#include <string>

class HexSampleWriter {
public:
    explicit HexSampleWriter(const std::string& path);

    void write(const Complex& sample);

private:
    std::ofstream file;
};
