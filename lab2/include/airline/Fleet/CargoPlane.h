/**
 * @file Fleet/CargoPlane.h
 * @brief Declaration of CargoPlane.
 */

#ifndef AIRLINE_FLEET_CARGOPLANE_H
#define AIRLINE_FLEET_CARGOPLANE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Fleet/Aircraft.h"

namespace airline {

/** @brief Freighter aircraft. */
class CargoPlane : public Aircraft {
public:
    CargoPlane();
    CargoPlane(std::string registration, AircraftType type, int year, FuelTank tank,
               double cargoCapacity, std::string loadingSystem);

    bool loadCargo(double weight);
    double unloadCargo(double weight);
    double availableCapacity() const;
    bool canCarry(double weight) const;
    std::string category() const override;

    double getCargoCapacity() const { return cargoCapacity_; }
    double getLoadedCargo() const { return loadedCargo_; }
    std::string getLoadingSystem() const { return loadingSystem_; }

private:
    double cargoCapacity_;
    std::string loadingSystem_;
    double loadedCargo_;
};

} // namespace airline

#endif // AIRLINE_FLEET_CARGOPLANE_H
