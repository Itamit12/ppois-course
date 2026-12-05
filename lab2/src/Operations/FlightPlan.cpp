/**
 * @file Operations/FlightPlan.cpp
 * @brief Implementation of FlightPlan.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

FlightPlan::FlightPlan()
    : flight_(nullptr), route_(nullptr), cruiseAltitude_(kDefaultCruiseAltitude),
      fuelRequired_(0.0), approved_(false) {}

FlightPlan::FlightPlan(Flight* flight, FlightRoute* route, double cruiseAltitude)
    : flight_(flight), route_(route), cruiseAltitude_(cruiseAltitude),
      fuelRequired_(0.0), approved_(false) {}

double FlightPlan::calculateFuel() {
    if (route_ == nullptr) {
        throw InvalidRouteException("Flight plan has no route");
    }
    const double distance = route_->calculateDistance();
    fuelRequired_ = distance * kFuelLitersPerKm; // average liters per kilometer
    return fuelRequired_;
}

bool FlightPlan::approve() {
    if (!isValid()) {
        throw InvalidFlightException("Flight plan is incomplete");
    }
    approved_ = true;
    return approved_;
}

void FlightPlan::reject() {
    approved_ = false;
}

bool FlightPlan::isValid() const {
    return flight_ != nullptr && route_ != nullptr && cruiseAltitude_ > 0.0 &&
           fuelRequired_ > 0.0;
}

} // namespace airline
