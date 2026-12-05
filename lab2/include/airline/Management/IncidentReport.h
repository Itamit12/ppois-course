/**
 * @file Management/IncidentReport.h
 * @brief Declaration of IncidentReport.
 */

#ifndef AIRLINE_MANAGEMENT_INCIDENTREPORT_H
#define AIRLINE_MANAGEMENT_INCIDENTREPORT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Safety or service incident on a flight. */
class IncidentReport {
public:
    IncidentReport();
    IncidentReport(Flight* flight, int severity, std::string description);

    void escalate();
    void resolve();
    bool isCritical() const;

    Flight* getFlight() const { return flight_; }
    int getSeverity() const { return severity_; }
    std::string getDescription() const { return description_; }
    bool isResolved() const { return resolved_; }

private:
    Flight* flight_;
    int severity_;
    std::string description_;
    bool resolved_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_INCIDENTREPORT_H
