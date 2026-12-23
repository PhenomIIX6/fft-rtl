#include "ReportWriter.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

std::string formatHex(uint64_t code, Format format) {
    const uint64_t width = format.width();
    const uint64_t mask = (width >= 64) ? ~uint64_t{0} : ((uint64_t{1} << width) - 1);
    const size_t digits = static_cast<size_t>((width + 3) / 4);

    std::ostringstream out;
    out << "0x" << std::hex << std::setw(static_cast<int>(digits))
        << std::setfill('0') << (code & mask);
    return out.str();
}

} // namespace

std::string formatMismatch(const Mismatch& mismatch, Format format) {
    std::ostringstream out;
    out << "mismatch"
        << " frame=" << mismatch.frame
        << " stage=" << mismatch.stage
        << " subarray=" << mismatch.subarray
        << " offset=" << mismatch.offset
        << " side=" << (mismatch.isRight ? "right" : "left")
        << " component=" << (mismatch.isImag ? "im" : "re")
        << " cycle=" << mismatch.cycle
        << " expected=" << formatHex(mismatch.expectedCode, format)
        << "(" << mismatch.expectedCode << ")"
        << " actual=" << formatHex(mismatch.actualCode, format)
        << "(" << mismatch.actualCode << ")"
        << " diff_lsb=" << mismatch.diffLsb
        << " xor_mask=" << formatHex(mismatch.xorMask, format);
    return out.str();
}

TextReportWriter::TextReportWriter(const std::string& path, Format format)
    : file(path, std::ios::out | std::ios::trunc), format(format) {
    if (!file) {
        throw std::runtime_error("report: cannot open " + path);
    }
}

TextReportWriter::~TextReportWriter() = default;

void TextReportWriter::writeMismatch(const Mismatch& mismatch) {
    file << formatMismatch(mismatch, format) << '\n';
    if (!file) {
        throw std::runtime_error("report: write failed");
    }
}

void TextReportWriter::writeCountMismatch(const CountMismatch& mismatch) {
    file << "count_mismatch"
         << " frame=" << mismatch.frame
         << " expected_events=" << mismatch.expectedEvents
         << " actual_events=" << mismatch.actualEvents
         << '\n';
    if (!file) {
        throw std::runtime_error("report: write failed");
    }
}

void TextReportWriter::writeSummary(const VerificationSummary& summary) {
    file << "summary"
         << " frames=" << summary.frames
         << " butterflies_checked=" << summary.butterfliesChecked
         << " mismatches=" << summary.mismatches
         << " missing_events=" << summary.missingEvents
         << " extra_events=" << summary.extraEvents
         << " rtl_cycles=" << summary.rtlCycles
         << " latency_cycles=" << summary.latencyCycles
         << '\n';
    if (!file) {
        throw std::runtime_error("report: write failed");
    }
}
