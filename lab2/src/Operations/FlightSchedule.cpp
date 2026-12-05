/**
 * @file Operations/FlightSchedule.cpp
 * @brief Implementation of FlightSchedule.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

FlightSchedule::FlightSchedule() : season_("Summer") {}

FlightSchedule::FlightSchedule(std::string season) : season_(std::move(season)) {}

void FlightSchedule::addFlight(Flight* flight) {
    if (flight == nullptr) {
        throw InvalidFlightException("Cannot add a null flight");
    }
    const bool duplicate = std::any_of(flights_.begin(), flights_.end(),
                                       [flight](const Flight* existing) {
                                           return existing->getNumber() == flight->getNumber();
                                       });
    if (duplicate) {
        throw InvalidFlightException("Flight " + flight->getNumber() + " already exists");
    }
    flights_.push_back(flight);
}

bool FlightSchedule::removeFlight(const std::string& number) {
    const auto it = std::find_if(flights_.begin(), flights_.end(),
                                 [&number](const Flight* flight) {
                                     return flight->getNumber() == number;
                                 });
    if (it == flights_.end()) {
        return false;
    }
    flights_.erase(it);
    return true;
}

std::vector<Flight*> FlightSchedule::findFlights(const std::string& originCode,
                                                 const std::string& destinationCode) const {
    std::vector<Flight*> result;
    for (Flight* flight : flights_) {
        if (flight->getRoute() == nullptr ||
            flight->getRoute()->getOrigin() == nullptr ||
            flight->getRoute()->getDestination() == nullptr) {
            continue;
        }
        const bool sameRoute =
            flight->getRoute()->getOrigin()->getCode() == originCode &&
            flight->getRoute()->getDestination()->getCode() == destinationCode;
        if (sameRoute && flight->getStatus() != "Cancelled") {
            result.push_back(flight);
        }
    }
    return result;
}

bool FlightSchedule::hasConflict(const Flight& flight) const {
    if (flight.getAircraft() == nullptr) {
        return false;
    }
    return std::any_of(flights_.begin(), flights_.end(), [&flight](const Flight* existing) {
        return existing != &flight && existing->getStatus() != "Cancelled" &&
               existing->getAircraft() == flight.getAircraft() &&
               existing->getDepartureDate().isSameDay(flight.getDepartureDate());
    });
}

std::vector<Flight*> FlightSchedule::flightsOn(const Date& date) const {
    std::vector<Flight*> result;
    for (Flight* flight : flights_) {
        if (flight->getDepartureDate().isSameDay(date)) {
            result.push_back(flight);
        }
    }
    return result;
}

} // namespace airline
