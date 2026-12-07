#ifndef CLINIC_REPORT_FORMATTER_H
#define CLINIC_REPORT_FORMATTER_H

#include <iosfwd>

class ReportFormatter {
protected:
    void writeRule(std::ostream& out, char fill = '=') const;
    void writeHeading(std::ostream& out, const char* heading) const;
};

// Private inheritance: the formatter is an implementation detail of ClinicReport.
class ClinicReport : private ReportFormatter {
public:
    void writeHeader(std::ostream& out) const;
};

// Protected inheritance: selected formatter operations are reused by this derived type.
class QueueAudit : protected ReportFormatter {
public:
    void writeWaitingHeader(std::ostream& out) const;
};

#endif
