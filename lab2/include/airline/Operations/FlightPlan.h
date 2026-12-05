/**
 * @file Operations/FlightPlan.h
 * @brief Declaration of FlightPlan.
 */

#ifndef AIRLINE_OPERATIONS_FLIGHTPLAN_H
#define AIRLINE_OPERATIONS_FLIGHTPLAN_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Pre-flight plan with fuel and altitude. */
class FlightPlan {
public:
    FlightPlan();
    FlightPlan(Flight* flight, FlightRoute* route, double cruiseAltitude);

    double calculateFuel();
    bool approve();
    void reject();
    bool isValid() const;

    Flight* getFlight() const { return flight_; }
    FlightRoute* getRoute() const { return route_; }
    double getFuelRequired() const { return fuelRequired_; }
    double getCruiseAltitude() const { return cruiseAltitude_; }
    bool isApproved() const { return approved_; }

private:
    Flight* flight_;
    FlightRoute* route_;
    double cruiseAltitude_;
    double fuelRequired_;
    bool approved_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_FLIGHTPLAN_H
