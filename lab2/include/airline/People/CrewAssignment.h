/**
 * @file People/CrewAssignment.h
 * @brief Declaration of CrewAssignment.
 */

#ifndef AIRLINE_PEOPLE_CREWASSIGNMENT_H
#define AIRLINE_PEOPLE_CREWASSIGNMENT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Assignment of a crew to a concrete flight. */
class CrewAssignment {
public:
    CrewAssignment();
    CrewAssignment(Crew* crew, Flight* flight, std::string role, Date assignedAt);

    bool confirm();
    void release();
    bool isActive() const;

    Crew* getCrew() const { return crew_; }
    Flight* getFlight() const { return flight_; }
    std::string getRole() const { return role_; }

private:
    Crew* crew_;
    Flight* flight_;
    std::string role_;
    Date assignedAt_;
    bool active_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_CREWASSIGNMENT_H
