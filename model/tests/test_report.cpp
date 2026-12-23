#include "doctest.h"

#include "ButterflyEvent.hpp"
#include "Complex.hpp"
#include "Fixedpoint.hpp"
#include "ISampleSource.hpp"
#include "Report.hpp"
#include "ReportWriter.hpp"
#include "Verifier.hpp"

#include <cstdio>
#include <fstream>
#include <string>
#include <vector>

namespace {

class FakeSource : public ISampleSource {
public:
    explicit FakeSource(std::vector<ButterflyEvent> events)
        : events(std::move(events)) {}

    void startFrame(const std::vector<Complex>&) override {
        index = 0;
    }

    std::optional<ButterflyEvent> next() override {
        if (index >= events.size()) {
            return std::nullopt;
        }
        return events[index++];
    }

private:
    std::vector<ButterflyEvent> events;
    size_t index = 0;
};

ButterflyEvent makeEvent(const Format& fmt, const std::string& leftRe, const std::string& rightRe) {
    return ButterflyEvent{
        1, 2, 3, 0, 7,
        Complex(Fixedpoint(leftRe, 16, fmt), Fixedpoint("0000", 16, fmt)),
        Complex(Fixedpoint(rightRe, 16, fmt), Fixedpoint("0000", 16, fmt))
    };
}

std::vector<std::string> readLines(const std::string& path) {
    std::ifstream in(path);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

} // namespace

TEST_CASE("TextReportWriter formats mismatch lines") {
    const Format fmt {16, 2};
    const std::string path = "report_test.txt";

    Mismatch mismatch;
    mismatch.frame = 3;
    mismatch.stage = 4;
    mismatch.subarray = 7;
    mismatch.offset = 12;
    mismatch.isRight = true;
    mismatch.isImag = true;
    mismatch.cycle = 2417;
    mismatch.expectedCode = 0x1a2b;
    mismatch.actualCode = 0x1a2a;
    mismatch.diffLsb = -1;
    mismatch.xorMask = 1;

    CHECK(formatMismatch(mismatch, fmt) ==
          "mismatch frame=3 stage=4 subarray=7 offset=12 side=right component=im "
          "cycle=2417 expected=0x1a2b(6699) actual=0x1a2a(6698) diff_lsb=-1 xor_mask=0x0001");

    {
        TextReportWriter writer(path, fmt);
        writer.writeMismatch(mismatch);
        writer.writeSummary(VerificationSummary{1, 1, 1, 0, 0, 0, 0});
    }

    const std::vector<std::string> lines = readLines(path);
    REQUIRE(lines.size() == 2);
    CHECK(lines[0] == formatMismatch(mismatch, fmt));
    CHECK(lines[1] ==
          "summary frames=1 butterflies_checked=1 mismatches=1 missing_events=0 "
          "extra_events=0 rtl_cycles=0 latency_cycles=0");

    std::remove(path.c_str());
}

TEST_CASE("Verifier reports mismatches between sources") {
    const Format fmt {16, 2};
    const std::string path = "verifier_report_test.txt";

    std::vector<ButterflyEvent> expectedEvents;
    expectedEvents.push_back(makeEvent(fmt, "2800", "1400"));
    std::vector<ButterflyEvent> actualEvents;
    actualEvents.push_back(makeEvent(fmt, "2800", "1401"));

    FakeSource expected(expectedEvents);
    FakeSource actual(actualEvents);

    {
        TextReportWriter writer(path, fmt);
        Verifier verifier(expected, actual, writer, fmt);
        verifier.verifyFrame(0);
        const VerificationSummary summary = verifier.finish();
        CHECK(summary.frames == 1);
        CHECK(summary.butterfliesChecked == 1);
        CHECK(summary.mismatches == 1);
    }

    const std::vector<std::string> lines = readLines(path);
    REQUIRE(lines.size() == 2);
    CHECK(lines[0].find("frame=0") != std::string::npos);
    CHECK(lines[0].find("side=right") != std::string::npos);
    CHECK(lines[0].find("component=re") != std::string::npos);
    CHECK(lines[0].find("diff_lsb=1") != std::string::npos);
    CHECK(lines[1].find("mismatches=1") != std::string::npos);

    std::remove(path.c_str());
}
