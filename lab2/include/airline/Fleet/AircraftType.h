/**
 * @file Fleet/AircraftType.h
 * @brief Declaration of AircraftType.
 */

#ifndef AIRLINE_FLEET_AIRCRAFTTYPE_H
#define AIRLINE_FLEET_AIRCRAFTTYPE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Technical characteristics of an aircraft model. */
class AircraftType {
public:
    AircraftType();
    AircraftType(std::string manufacturer, std::string model, int seatCapacity,
                 double maxRange, double fuelBurnPerKm);

    bool canReach(double distance) const;
    double estimateFuel(double distance) const;
    bool isWideBody() const;
    bool validate() const;

    std::string getManufacturer() const { return manufacturer_; }
    std::string getModel() const { return model_; }
    int getSeatCapacity() const { return seatCapacity_; }
    double getMaxRange() const { return maxRange_; }
    double getFuelBurnPerKm() const { return fuelBurnPerKm_; }

private:
    std::string manufacturer_;
    std::string model_;
    int seatCapacity_;
    double maxRange_;
    double fuelBurnPerKm_;
};

} // namespace airline

#endif // AIRLINE_FLEET_AIRCRAFTTYPE_H
