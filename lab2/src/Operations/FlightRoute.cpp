/**
 * @file Operations/FlightRoute.cpp
 * @brief Implementation of FlightRoute.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

FlightRoute::FlightRoute() : origin_(nullptr), destination_(nullptr), distance_(0.0) {}

FlightRoute::FlightRoute(Airport* origin, Airport* destination)
    : origin_(origin), destination_(destination), distance_(0.0) {
    distance_ = calculateDistance();
}

double FlightRoute::calculateDistance() const {
    if (origin_ == nullptr || destination_ == nullptr) {
        return 0.0;
    }
    return origin_->distanceTo(*destination_);
}

double FlightRoute::estimateDuration(double speedKmH) const {
    if (speedKmH <= 0.0) {
        throw InvalidRouteException("Speed must be positive");
    }
    return calculateDistance() / speedKmH;
}

void FlightRoute::addWaypoint(const std::string& waypoint) {
    if (waypoint.empty()) {
        throw InvalidRouteException("Waypoint cannot be empty");
    }
    waypoints_.push_back(waypoint);
    distance_ = calculateDistance();
}

bool FlightRoute::isDirect() const {
    return waypoints_.empty();
}

} // namespace airline
