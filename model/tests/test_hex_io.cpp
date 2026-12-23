#include "doctest.h"
#include "HexSampleReader.hpp"
#include "HexSampleWriter.hpp"

#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

void writeTextFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::trunc);
    out << content;
}

} // namespace

TEST_CASE("HexSampleWriter and HexSampleReader round-trip Q2.14") {
    const std::string path = "hex_io_test.hex";
    const Format fmt {16, 2};

    std::vector<Complex> samples;
    samples.emplace_back(Fixedpoint("2800", 16, fmt), Fixedpoint("d800", 16, fmt));
    samples.emplace_back(Fixedpoint("f000", 16, fmt), Fixedpoint("0001", 16, fmt));

    {
        HexSampleWriter writer(path);
        for (const Complex& sample : samples) {
            writer.write(sample);
        }
    }

    HexSampleReader reader(path, fmt);
    Frames read = reader.read(1, 2);

    REQUIRE(read.size() == 1);
    REQUIRE(read[0].size() == 2);
    CHECK(read[0][0].re.getHexStr() == "2800");
    CHECK(read[0][0].im.getHexStr() == "d800");
    CHECK(read[0][0].re.getDouble() == doctest::Approx(0.625).epsilon(1e-6));
    CHECK(read[0][0].im.getDouble() == doctest::Approx(-0.625).epsilon(1e-6));
    CHECK(read[0][1].re.getHexStr() == "f000");
    CHECK(read[0][1].im.getHexStr() == "0001");

    std::remove(path.c_str());
}

TEST_CASE("HexSampleReader supports width not multiple of 4") {
    const Format fmt {13, 3}; // frac = 10, hex digits = 4

    CHECK(Fixedpoint("0abc", 16, fmt).getHexStr() == "0abc");
    CHECK(Fixedpoint("1abc", 16, fmt).getHexStr() == "1abc");
    CHECK(Fixedpoint("1abc", 16, fmt).getDouble() < 0.0);
    CHECK_THROWS_AS(Fixedpoint("2abc", 16, fmt), std::invalid_argument);

    const std::string path = "hex_io_width13.hex";
    writeTextFile(path, "0abc 1abc\n");

    HexSampleReader reader(path, fmt);
    Frames frames = reader.read(1, 1);
    REQUIRE(frames.size() == 1);
    REQUIRE(frames[0].size() == 1);
    CHECK(frames[0][0].re.getHexStr() == "0abc");
    CHECK(frames[0][0].im.getHexStr() == "1abc");

    std::remove(path.c_str());
}

TEST_CASE("HexSampleReader accepts uppercase hex") {
    const std::string path = "hex_io_upper.hex";
    const Format fmt {16, 2};
    writeTextFile(path, "D800 2800\n");

    HexSampleReader reader(path, fmt);
    Frames frames = reader.read(1, 1);
    REQUIRE(frames.size() == 1);
    REQUIRE(frames[0].size() == 1);
    CHECK(frames[0][0].re.getHexStr() == "d800");
    CHECK(frames[0][0].im.getHexStr() == "2800");

    std::remove(path.c_str());
}

TEST_CASE("HexSampleReader reports errors") {
    const Format fmt {16, 2};

    CHECK_THROWS_AS(HexSampleReader("missing_hex_file.hex", fmt).read(1, 1),
                    std::runtime_error);

    const std::string path = "hex_io_bad.hex";

    writeTextFile(path, "2800 d800\n");
    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 2), std::runtime_error);
    }

    writeTextFile(path, "123 456\n");
    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 1), std::runtime_error);
    }

    writeTextFile(path, "zz00 0000\n");
    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 1), std::runtime_error);
    }

    writeTextFile(path, "2800\n");
    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 1), std::runtime_error);
    }

    writeTextFile(path, "2800 0000\n2800 0000\n");
    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 1), std::runtime_error);
    }

    {
        HexSampleReader reader(path, fmt);
        CHECK_THROWS_AS(reader.read(1, 0), std::invalid_argument);
    }

    std::remove(path.c_str());
}

TEST_CASE("HexSampleWriter reports path errors") {
    CHECK_THROWS_AS(HexSampleWriter("no_such_directory_xyz/out.hex"),
                    std::runtime_error);
}
