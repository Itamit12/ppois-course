/**
 * @file People/Dispatcher.cpp
 * @brief Implementation of Dispatcher.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Dispatcher::Dispatcher() : shift_("Day") {}

Dispatcher::Dispatcher(const Employee& base, std::string shift,
                       std::string radioCallsign)
    : Employee(base), shift_(std::move(shift)), radioCallsign_(std::move(radioCallsign)) {}

bool Dispatcher::assignFlight(Flight& flight, Crew& crew) {
    if (!crew.isComplete()) {
        throw CrewUnavailableException("Crew is not complete for flight " + flight.getNumber());
    }
    if (flight.getStatus() == "Cancelled") {
        throw InvalidFlightException("Cannot assign crew to a cancelled flight");
    }
    flight.setStatus("CrewAssigned");
    return true;
}

void Dispatcher::releaseFlight(Flight& flight) {
    if (flight.getStatus() == "Cancelled") {
        throw InvalidFlightException("Cancelled flight cannot be released");
    }
    flight.setStatus("Scheduled");
}

void Dispatcher::handleEmergency(const IncidentReport& report) {
    if (report.isCritical()) {
        radioCallsign_ = "EMERGENCY";
    }
}

bool Dispatcher::isOnShift(const std::string& shift) const {
    return shift_ == shift;
}

} // namespace airline
