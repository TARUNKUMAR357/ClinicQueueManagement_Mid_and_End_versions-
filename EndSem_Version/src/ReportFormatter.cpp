#include "ReportFormatter.h"
#include <iomanip>
#include <ostream>
#include <string>

void ReportFormatter::writeRule(std::ostream& out, char fill) const {
    const auto oldFlags = out.flags();
    const char oldFill = out.fill();
    out << std::right << std::setfill(fill) << std::setw(46) << "" << std::setfill(oldFill) << '\n';
    out.flags(oldFlags);
    out.fill(oldFill);
}

void ReportFormatter::writeHeading(std::ostream& out, const char* heading) const {
    writeRule(out);
    out << "  " << heading << '\n';
    writeRule(out);
}

void ClinicReport::writeHeader(std::ostream& out) const {
    writeHeading(out, "CLINIC REPORT");
}

void QueueAudit::writeWaitingHeader(std::ostream& out) const {
    writeHeading(out, "WAITING QUEUE");
}
