#pragma once

#include <cstdint>

struct Mismatch {
    uint64_t frame = 0;
    uint32_t stage = 0;
    uint32_t subarray = 0;
    uint32_t offset = 0;
    bool isRight = false;
    bool isImag = false;
    uint64_t cycle = 0;

    uint64_t expectedCode = 0;
    uint64_t actualCode = 0;
    int64_t diffLsb = 0;
    uint64_t xorMask = 0;
};

struct CountMismatch {
    uint64_t frame = 0;
    uint64_t expectedEvents = 0;
    uint64_t actualEvents = 0;
};

struct VerificationSummary {
    uint64_t frames = 0;
    uint64_t butterfliesChecked = 0;
    uint64_t mismatches = 0;
    uint64_t missingEvents = 0;
    uint64_t extraEvents = 0;
    uint64_t rtlCycles = 0;
    uint64_t latencyCycles = 0;
};
