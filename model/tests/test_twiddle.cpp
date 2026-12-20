#include "doctest.h"
#include "TwiddleFactorsRom.hpp"
#include "TwiddleRomFile.hpp"

#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string toBin(uint64_t value, uint32_t width) {
    std::string bits;
    bits.reserve(width);
    for (int i = static_cast<int>(width) - 1; i >= 0; --i) {
        bits.push_back(((value >> i) & 1ULL) ? '1' : '0');
    }
    return bits;
}

std::string makeToken(uint64_t re, uint64_t im, uint32_t width) {
    return toBin(re, width) + toBin(im, width);
}

void writeTextFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::trunc);
    out << content;
}

} // namespace

TEST_CASE("TwiddleRomFile parses binary complex entries") {
    const std::string path = "twiddle_rom_test.bin";
    const uint32_t width = 16;
    const Format fmt {16, 2};

    writeTextFile(
        path,
        makeToken(0x0100, 0x0010, width) + "\n" +
        makeToken(0x0200, 0x0020, width) + "\n" +
        makeToken(0x0300, 0x0030, width) + "\n" +
        makeToken(0x0400, 0x0040, width) + "\n" +
        makeToken(0x0500, 0x0050, width) + "\n");

    TwiddleRomFile file(path, 16, fmt);
    const auto& entries = file.entries();

    REQUIRE(entries.size() == 5);
    CHECK(entries[0].re.getHexStr() == "0100");
    CHECK(entries[0].im.getHexStr() == "0010");
    CHECK(entries[4].re.getHexStr() == "0500");
    CHECK(entries[4].im.getHexStr() == "0050");

    std::remove(path.c_str());
}

TEST_CASE("TwiddleFactorsRom expands quadrants like RTL") {
    const std::string path = "twiddle_rom_test.bin";
    const uint32_t width = 16;
    const Format fmt {16, 2};

    writeTextFile(
        path,
        makeToken(0x0100, 0x0010, width) + "\n" +
        makeToken(0x0200, 0x0020, width) + "\n" +
        makeToken(0x0300, 0x0030, width) + "\n" +
        makeToken(0x0400, 0x0040, width) + "\n" +
        makeToken(0x0500, 0x0050, width) + "\n");

    TwiddleRomFile file(path, 16, fmt);
    TwiddleFactorsRom rom(file.entries(), 16);

    CHECK(rom[0].re.getHexStr() == "0100");
    CHECK(rom[0].im.getHexStr() == "0010");
    CHECK(rom[1].re.getHexStr() == "0200");
    CHECK(rom[1].im.getHexStr() == "0020");
    CHECK(rom[4].re.getHexStr() == "0500");
    CHECK(rom[4].im.getHexStr() == "0050");

    // addr 5: quadrant 1, control 01 -> (-im, re) of entry 1
    CHECK(rom[5].re.getHexStr() == "ffe0");
    CHECK(rom[5].im.getHexStr() == "0200");

    // addr 8: entry 0, control 10 -> (-re, -im)
    CHECK(rom[8].re.getHexStr() == "ff00");
    CHECK(rom[8].im.getHexStr() == "fff0");

    // addr 12: special point, entry 4, control 10 -> (-re, -im)
    CHECK(rom[12].re.getHexStr() == "fb00");
    CHECK(rom[12].im.getHexStr() == "ffb0");

    // addr 15: quadrant 3, control 11 -> (im, -re) of entry 3
    CHECK(rom[15].re.getHexStr() == "0040");
    CHECK(rom[15].im.getHexStr() == "fc00");

    std::remove(path.c_str());
}

TEST_CASE("TwiddleRomFile reports malformed input") {
    const Format fmt {16, 2};

    CHECK_THROWS_AS(TwiddleRomFile("missing_twiddle_file.bin", 16, fmt),
                    std::runtime_error);

    const std::string path = "twiddle_rom_bad.bin";
    writeTextFile(path, makeToken(0x0100, 0x0010, 16) + "\n");
    CHECK_THROWS_AS(TwiddleRomFile(path, 16, fmt), std::runtime_error);

    writeTextFile(path, std::string(33, '0'));
    CHECK_THROWS_AS(TwiddleRomFile(path, 8, fmt), std::runtime_error);

    std::remove(path.c_str());
}
