/**
 * @file Fleet/Aircraft.cpp
 * @brief Implementation of Aircraft.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Aircraft::Aircraft()
    : year_(0), status_("Available") {}

Aircraft::Aircraft(std::string registration, AircraftType type, int year, FuelTank tank)
    : registration_(std::move(registration)), type_(std::move(type)), year_(year),
      status_("Available"), fuelTank_(tank) {}

bool Aircraft::isAvailable() const {
    return status_ == "Available";
}

double Aircraft::calculateFuel(double distance) const {
    return type_.estimateFuel(distance);
}

void Aircraft::assignToFlight(Flight& flight) {
    if (!isAvailable()) {
        throw AircraftUnavailableException("Aircraft " + registration_ +
                                           " is not available (status: " + status_ + ")");
    }
    if (flight.getAircraft() != this) {
        throw InvalidFlightException("Flight is linked to another aircraft");
    }
    status_ = "InFlight";
}

void Aircraft::sendToMaintenance() {
    if (status_ == "InFlight") {
        throw AircraftUnavailableException("Cannot send an in-flight aircraft to maintenance");
    }
    status_ = "Maintenance";
}

int Aircraft::age(int currentYear) const {
    return std::max(0, currentYear - year_);
}

double Aircraft::currentRange() const {
    if (type_.getFuelBurnPerKm() <= 0.0) {
        return 0.0;
    }
    return fuelTank_.getLevel() / type_.getFuelBurnPerKm();
}

void Aircraft::addEngine(const Engine& engine) {
    engines_.push_back(engine);
}

double Aircraft::totalThrust() const {
    double total = 0.0;
    for (const Engine& engine : engines_) {
        total += engine.getThrust();
    }
    return total;
}

} // namespace airline
