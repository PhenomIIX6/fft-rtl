#include "doctest.h"

#include "HexWriter.hpp"

#include <cstdio>
#include <fstream>
#include <string>

TEST_CASE("HexWriter Q2.14") {
    char* path = "hexwriter_test.hex";

    {
        HexWriter writer(path, 16);
        writer.write(0x0000, 0);
        writer.write(0x0001, 0);
        writer.write((uint64_t)(int64_t)-1, 0);
        writer.write(0x7fff, 0);
        writer.write(0x8000, 0);
    }

    std::ifstream file(path);
    REQUIRE(file.is_open());

    std::string line;

    std::getline(file, line);
    CHECK(line == "0000 0000");
    std::getline(file, line);
    CHECK(line == "0001 0000");
    std::getline(file, line);
    CHECK(line == "ffff 0000");
    std::getline(file, line);
    CHECK(line == "7fff 0000");
    std::getline(file, line);
    CHECK(line == "8000 0000");

    std::remove(path);
}
