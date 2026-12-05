/**
 * @file Operations/FlightRoute.h
 * @brief Declaration of FlightRoute.
 */

#ifndef AIRLINE_OPERATIONS_FLIGHTROUTE_H
#define AIRLINE_OPERATIONS_FLIGHTROUTE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Route between two airports. */
class FlightRoute {
public:
    FlightRoute();
    FlightRoute(Airport* origin, Airport* destination);

    double calculateDistance() const;
    double estimateDuration(double speedKmH) const;
    void addWaypoint(const std::string& waypoint);
    bool isDirect() const;

    Airport* getOrigin() const { return origin_; }
    Airport* getDestination() const { return destination_; }
    double getDistance() const { return distance_; }
    std::vector<std::string> getWaypoints() const { return waypoints_; }

private:
    Airport* origin_;
    Airport* destination_;
    double distance_;
    std::vector<std::string> waypoints_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_FLIGHTROUTE_H
