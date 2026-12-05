/**
 * @file Fleet/Aircraft.h
 * @brief Declaration of Aircraft.
 */

#ifndef AIRLINE_FLEET_AIRCRAFT_H
#define AIRLINE_FLEET_AIRCRAFT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Fleet/AircraftType.h"
#include "airline/Fleet/FuelTank.h"
#include "airline/Fleet/Engine.h"

namespace airline {

/** @brief Abstract aircraft. */
class Aircraft {
public:
    virtual ~Aircraft() = default;

    bool isAvailable() const;
    double calculateFuel(double distance) const;
    void assignToFlight(Flight& flight);
    void sendToMaintenance();
    int age(int currentYear) const;
    double currentRange() const;
    void addEngine(const Engine& engine);
    double totalThrust() const;
    virtual std::string category() const = 0;

    std::string getRegistration() const { return registration_; }
    AircraftType getType() const { return type_; }
    int getYear() const { return year_; }
    std::string getStatus() const { return status_; }
    FuelTank getFuelTank() const { return fuelTank_; }
    std::vector<Engine> getEngines() const { return engines_; }

protected:
    Aircraft();
    Aircraft(std::string registration, AircraftType type, int year, FuelTank tank);

    std::string registration_;
    AircraftType type_;
    int year_;
    std::string status_;
    FuelTank fuelTank_;
    std::vector<Engine> engines_;
};

} // namespace airline

#endif // AIRLINE_FLEET_AIRCRAFT_H
