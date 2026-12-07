#pragma once

#include <stdint.h>

#include <fstream>
#include <string>

class HexWriter {
public:
    HexWriter(const std::string& path, uint32_t width);
    void write(uint64_t re, uint64_t im);
private:
    std::string toHex(uint64_t code) const;

    std::ofstream file;
    uint32_t width;
    uint32_t digits;
};
