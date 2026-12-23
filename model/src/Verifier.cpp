#include "Verifier.hpp"

#include <iostream>
#include <string>

namespace {

struct CodeInfo {
    uint64_t raw;
    int64_t signedCode;
};

CodeInfo makeCodeInfo(const Fixedpoint& value, Format format) {
    const int64_t signedCode = static_cast<int64_t>(value.get().get_si());
    uint64_t raw = static_cast<uint64_t>(signedCode);
    if (format.width() < 64) {
        raw &= (uint64_t{1} << format.width()) - 1;
    }
    return {raw, signedCode};
}

} // namespace

Verifier::Verifier(
    ISampleSource& expected,
    ISampleSource& actual,
    IReportWriter& report,
    Format format)
    : expected(expected),
      actual(actual),
      report(report),
      format(format) {}

void Verifier::verifyFrame(uint64_t frame) {
    ++summary.frames;

    uint64_t expectedCount = 0;
    uint64_t actualCount = 0;

    while (true) {
        const std::optional<ButterflyEvent> expectedEvent = expected.next();
        const std::optional<ButterflyEvent> actualEvent = actual.next();

        if (!expectedEvent && !actualEvent) {
            break;
        }

        if (expectedEvent) {
            ++expectedCount;
        }
        if (actualEvent) {
            ++actualCount;
        }

        if (expectedEvent && actualEvent) {
            ++summary.butterfliesChecked;
            compareEvent(*expectedEvent, *actualEvent, frame);
        } else if (expectedEvent) {
            ++summary.missingEvents;
        } else {
            ++summary.extraEvents;
        }
    }

    if (expectedCount != actualCount) {
        report.writeCountMismatch(CountMismatch{frame, expectedCount, actualCount});
    }
}

void Verifier::compareEvent(
    const ButterflyEvent& expectedEvent,
    const ButterflyEvent& actualEvent,
    uint64_t frame) {
    compareComponent(
        expectedEvent.left.re, actualEvent.left.re,
        expectedEvent, actualEvent, frame, false, false);
    compareComponent(
        expectedEvent.left.im, actualEvent.left.im,
        expectedEvent, actualEvent, frame, false, true);
    compareComponent(
        expectedEvent.right.re, actualEvent.right.re,
        expectedEvent, actualEvent, frame, true, false);
    compareComponent(
        expectedEvent.right.im, actualEvent.right.im,
        expectedEvent, actualEvent, frame, true, true);
}

void Verifier::compareComponent(
    const Fixedpoint& expectedValue,
    const Fixedpoint& actualValue,
    const ButterflyEvent& expectedEvent,
    const ButterflyEvent& actualEvent,
    uint64_t frame,
    bool isRight,
    bool isImag) {
    const CodeInfo expectedCode = makeCodeInfo(expectedValue, format);
    const CodeInfo actualCode = makeCodeInfo(actualValue, format);

    if (expectedCode.raw == actualCode.raw) {
        return;
    }

    Mismatch mismatch;
    mismatch.frame = frame;
    mismatch.stage = expectedEvent.stage;
    mismatch.subarray = expectedEvent.subarray;
    mismatch.offset = expectedEvent.offset;
    mismatch.isRight = isRight;
    mismatch.isImag = isImag;
    mismatch.cycle = actualEvent.cycle;
    mismatch.expectedCode = expectedCode.raw;
    mismatch.actualCode = actualCode.raw;
    mismatch.diffLsb = actualCode.signedCode - expectedCode.signedCode;
    mismatch.xorMask = expectedCode.raw ^ actualCode.raw;

    report.writeMismatch(mismatch);
    ++summary.mismatches;

    if (!firstMismatchPrinted) {
        std::cout << formatMismatch(mismatch, format) << '\n';
        firstMismatchPrinted = true;
    }
}

VerificationSummary Verifier::finish() {
    report.writeSummary(summary);
    return summary;
}
