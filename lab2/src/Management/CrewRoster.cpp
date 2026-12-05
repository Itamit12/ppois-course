/**
 * @file Management/CrewRoster.cpp
 * @brief Implementation of CrewRoster.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

CrewRoster::CrewRoster() = default;

CrewRoster::CrewRoster(std::string month) : month_(std::move(month)) {}

void CrewRoster::assign(CrewAssignment* assignment) {
    if (assignment == nullptr) {
        throw CrewUnavailableException("Cannot assign a null crew assignment");
    }
    assignments_.push_back(assignment);
}

bool CrewRoster::unassign(const std::string& flightNumber) {
    const auto it = std::find_if(assignments_.begin(), assignments_.end(),
                                 [&flightNumber](const CrewAssignment* assignment) {
                                     return assignment->getFlight() != nullptr &&
                                            assignment->getFlight()->getNumber() == flightNumber;
                                 });
    if (it == assignments_.end()) {
        return false;
    }
    (*it)->release();
    assignments_.erase(it);
    return true;
}

Crew* CrewRoster::crewForFlight(const std::string& flightNumber) const {
    const auto it = std::find_if(assignments_.begin(), assignments_.end(),
                                 [&flightNumber](const CrewAssignment* assignment) {
                                     return assignment->getFlight() != nullptr &&
                                            assignment->getFlight()->getNumber() == flightNumber;
                                 });
    if (it == assignments_.end()) {
        throw FlightNotFoundException("No crew assignment for flight " + flightNumber);
    }
    return (*it)->getCrew();
}

bool CrewRoster::isCovered(const std::string& flightNumber) const {
    return std::any_of(assignments_.begin(), assignments_.end(),
                       [&flightNumber](const CrewAssignment* assignment) {
                           return assignment->getFlight() != nullptr &&
                                  assignment->getFlight()->getNumber() == flightNumber &&
                                  assignment->isActive();
                       });
}

} // namespace airline
