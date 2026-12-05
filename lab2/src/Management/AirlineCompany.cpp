/**
 * @file Management/AirlineCompany.cpp
 * @brief Implementation of AirlineCompany.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

AirlineCompany::AirlineCompany() : name_("Airline") {}

AirlineCompany::AirlineCompany(std::string name) : name_(std::move(name)) {}

void AirlineCompany::hire(Employee* employee) {
    if (employee == nullptr) {
        throw AirlineException("Cannot hire a null employee");
    }
    employees_.push_back(employee);
}

void AirlineCompany::addAircraft(Aircraft* aircraft) {
    if (aircraft == nullptr) {
        throw AircraftUnavailableException("Cannot add a null aircraft");
    }
    fleet_.push_back(aircraft);
}

void AirlineCompany::addRoute(FlightRoute* route) {
    if (route == nullptr) {
        throw InvalidRouteException("Cannot add a null route");
    }
    routes_.push_back(route);
}

void AirlineCompany::addHub(Hub* hub) {
    if (hub == nullptr) {
        throw AirlineException("Cannot add a null hub");
    }
    hubs_.push_back(hub);
}

std::vector<Flight*> AirlineCompany::findFlights(const std::string& originCode,
                                                 const std::string& destinationCode) const {
    return schedule_.findFlights(originCode, destinationCode);
}

Money AirlineCompany::totalRevenue() const {
    return revenue_;
}

Money AirlineCompany::paySalaries() {
    double total = 0.0;
    for (const Employee* employee : employees_) {
        total += employee->getSalary();
    }
    const Money payroll(total, revenue_.getCurrency());
    revenue_ = revenue_.subtract(payroll);
    return payroll;
}

int AirlineCompany::fleetSize() const {
    return static_cast<int>(fleet_.size());
}

} // namespace airline
