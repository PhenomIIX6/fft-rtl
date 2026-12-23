#pragma once

#include "ButterflyEvent.hpp"
#include "Fixedpoint.hpp"
#include "ISampleSource.hpp"
#include "Report.hpp"
#include "ReportWriter.hpp"

#include <cstdint>

class Verifier {
public:
    Verifier(
        ISampleSource& expected,
        ISampleSource& actual,
        IReportWriter& report,
        Format format);

    void verifyFrame(uint64_t frame);
    VerificationSummary finish();

private:
    void compareEvent(
        const ButterflyEvent& expectedEvent,
        const ButterflyEvent& actualEvent,
        uint64_t frame);

    void compareComponent(
        const Fixedpoint& expectedValue,
        const Fixedpoint& actualValue,
        const ButterflyEvent& expectedEvent,
        const ButterflyEvent& actualEvent,
        uint64_t frame,
        bool isRight,
        bool isImag);

    ISampleSource& expected;
    ISampleSource& actual;
    IReportWriter& report;
    Format format;
    VerificationSummary summary;
    bool firstMismatchPrinted = false;
};
