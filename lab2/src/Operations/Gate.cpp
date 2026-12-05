/**
 * @file Operations/Gate.cpp
 * @brief Implementation of Gate.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Gate::Gate() : terminal_(nullptr), available_(true), flight_(nullptr) {}

Gate::Gate(std::string number, Terminal* terminal)
    : number_(std::move(number)), terminal_(terminal), available_(true),
      flight_(nullptr) {}

bool Gate::assignFlight(Flight* flight) {
    if (flight == nullptr) {
        throw InvalidFlightException("Cannot assign a null flight to a gate");
    }
    if (!available_) {
        throw BookingException("Gate " + number_ + " is already occupied");
    }
    available_ = false;
    flight_ = flight;
    return true;
}

void Gate::release() {
    available_ = true;
    flight_ = nullptr;
}

bool Gate::isOccupied() const {
    return !available_;
}

bool Gate::supportsWideBody() const {
    return flight_ != nullptr && flight_->getAircraft() != nullptr &&
           flight_->getAircraft()->getType().isWideBody();
}

} // namespace airline
