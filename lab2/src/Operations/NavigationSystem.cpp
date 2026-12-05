/**
 * @file Operations/NavigationSystem.cpp
 * @brief Implementation of NavigationSystem.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

NavigationSystem::NavigationSystem() : version_("1.0"), waypointCount_(0) {}

NavigationSystem::NavigationSystem(std::string version, Date lastUpdate)
    : version_(std::move(version)), lastUpdate_(lastUpdate), waypointCount_(0) {}

void NavigationSystem::addWaypoint(int count) {
    if (count <= 0) {
        throw AirlineException("Waypoint count must be positive");
    }
    waypointCount_ += count;
}

double NavigationSystem::calculateBearing(double lat1, double lon1,
                                          double lat2, double lon2) const {
    const double pi = kPi;
    const double phi1 = lat1 * pi / kDegreesPerHalfTurn;
    const double phi2 = lat2 * pi / kDegreesPerHalfTurn;
    const double dLambda = (lon2 - lon1) * pi / kDegreesPerHalfTurn;
    const double y = std::sin(dLambda) * std::cos(phi2);
    const double x = std::cos(phi1) * std::sin(phi2) -
                     std::sin(phi1) * std::cos(phi2) * std::cos(dLambda);
    double bearing = std::atan2(y, x) * kDegreesPerHalfTurn / pi;
    if (bearing < 0.0) {
        bearing += kFullTurnDegrees;
    }
    return bearing;
}

bool NavigationSystem::isOutdated(const Date& today) const {
    return lastUpdate_.daysBetween(today) > kNavigationUpdateDays;
}

} // namespace airline
