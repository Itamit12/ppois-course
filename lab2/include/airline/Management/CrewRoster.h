/**
 * @file Management/CrewRoster.h
 * @brief Declaration of CrewRoster.
 */

#ifndef AIRLINE_MANAGEMENT_CREWROSTER_H
#define AIRLINE_MANAGEMENT_CREWROSTER_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Monthly crew roster. */
class CrewRoster {
public:
    CrewRoster();
    explicit CrewRoster(std::string month);

    void assign(CrewAssignment* assignment);
    bool unassign(const std::string& flightNumber);
    Crew* crewForFlight(const std::string& flightNumber) const;
    bool isCovered(const std::string& flightNumber) const;

    std::string getMonth() const { return month_; }
    std::vector<CrewAssignment*> getAssignments() const { return assignments_; }

private:
    std::vector<CrewAssignment*> assignments_;
    std::string month_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_CREWROSTER_H
