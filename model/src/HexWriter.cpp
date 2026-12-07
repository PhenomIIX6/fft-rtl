#include "HexWriter.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

HexWriter::HexWriter(const std::string& path, uint32_t width)
    : file(path, std::ios::out | std::ios::trunc),
      width(width),
      digits((width + 3) / 4) {
    if (!file) {
        throw std::runtime_error("cannot open output file: " + path);
    }
}

std::string HexWriter::toHex(uint64_t code) const {
    uint64_t mask = (width >= 64) ? ~uint64_t{0} : ((uint64_t{1} << width) - 1);
    uint64_t value = code & mask;

    std::ostringstream out;
    out << std::hex << std::setw(static_cast<int>(digits)) << std::setfill('0') << value;
    return out.str();
}

void HexWriter::write(uint64_t re, uint64_t im) {
    file << toHex(re) << ' ' << toHex(im) << '\n';
}
