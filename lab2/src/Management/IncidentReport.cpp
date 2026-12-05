/**
 * @file Management/IncidentReport.cpp
 * @brief Implementation of IncidentReport.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

IncidentReport::IncidentReport()
    : flight_(nullptr), severity_(0), resolved_(false) {}

IncidentReport::IncidentReport(Flight* flight, int severity, std::string description)
    : flight_(flight), severity_(severity), description_(std::move(description)),
      resolved_(false) {}

void IncidentReport::escalate() {
    if (resolved_) {
        throw AirlineException("Cannot escalate a resolved incident");
    }
    severity_ = std::min(kMaxIncidentSeverity, severity_ + 1);
}

void IncidentReport::resolve() {
    resolved_ = true;
}

bool IncidentReport::isCritical() const {
    return severity_ >= kCriticalIncidentSeverity;
}

} // namespace airline
