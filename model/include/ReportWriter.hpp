#pragma once

#include "Fixedpoint.hpp"
#include "Report.hpp"

#include <fstream>
#include <string>

class IReportWriter {
public:
    virtual ~IReportWriter() = default;

    virtual void writeMismatch(const Mismatch& mismatch) = 0;
    virtual void writeCountMismatch(const CountMismatch& mismatch) = 0;
    virtual void writeSummary(const VerificationSummary& summary) = 0;
};

class TextReportWriter : public IReportWriter {
public:
    TextReportWriter(const std::string& path, Format format);
    ~TextReportWriter() override;

    void writeMismatch(const Mismatch& mismatch) override;
    void writeCountMismatch(const CountMismatch& mismatch) override;
    void writeSummary(const VerificationSummary& summary) override;

private:
    std::ofstream file;
    Format format;
};

std::string formatMismatch(const Mismatch& mismatch, Format format);
