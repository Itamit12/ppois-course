/**
 * @file Management/AirlineCompany.h
 * @brief Declaration of AirlineCompany.
 */

#ifndef AIRLINE_MANAGEMENT_AIRLINECOMPANY_H
#define AIRLINE_MANAGEMENT_AIRLINECOMPANY_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"
#include "airline/Operations/FlightSchedule.h"

namespace airline {

/** @brief Root aggregate of the airline. */
class AirlineCompany {
public:
    AirlineCompany();
    explicit AirlineCompany(std::string name);

    void hire(Employee* employee);
    void addAircraft(Aircraft* aircraft);
    void addRoute(FlightRoute* route);
    void addHub(Hub* hub);
    std::vector<Flight*> findFlights(const std::string& originCode,
                                     const std::string& destinationCode) const;
    Money totalRevenue() const;
    Money paySalaries();
    int fleetSize() const;

    std::string getName() const { return name_; }
    std::vector<Aircraft*> getFleet() const { return fleet_; }
    std::vector<Employee*> getEmployees() const { return employees_; }
    std::vector<FlightRoute*> getRoutes() const { return routes_; }
    std::vector<Hub*> getHubs() const { return hubs_; }
    FlightSchedule getSchedule() const { return schedule_; }

private:
    std::string name_;
    std::vector<Aircraft*> fleet_;
    std::vector<Employee*> employees_;
    std::vector<FlightRoute*> routes_;
    std::vector<Hub*> hubs_;
    FlightSchedule schedule_;
    Money revenue_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_AIRLINECOMPANY_H
