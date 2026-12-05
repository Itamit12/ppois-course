/**
 * @file Fleet/CargoPlane.cpp
 * @brief Implementation of CargoPlane.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

CargoPlane::CargoPlane() : cargoCapacity_(0.0), loadedCargo_(0.0) {}

CargoPlane::CargoPlane(std::string registration, AircraftType type, int year,
                       FuelTank tank, double cargoCapacity, std::string loadingSystem)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      cargoCapacity_(cargoCapacity), loadingSystem_(std::move(loadingSystem)),
      loadedCargo_(0.0) {}

bool CargoPlane::loadCargo(double weight) {
    if (weight <= 0.0) {
        throw InvalidCargoException("Cargo weight must be positive");
    }
    if (weight > availableCapacity()) {
        throw CargoCapacityExceededException("Cargo capacity exceeded");
    }
    loadedCargo_ += weight;
    return true;
}

double CargoPlane::unloadCargo(double weight) {
    if (weight <= 0.0 || weight > loadedCargo_) {
        throw InvalidCargoException("Cannot unload the requested weight");
    }
    loadedCargo_ -= weight;
    return loadedCargo_;
}

double CargoPlane::availableCapacity() const {
    return cargoCapacity_ - loadedCargo_;
}

bool CargoPlane::canCarry(double weight) const {
    return weight > 0.0 && weight <= availableCapacity();
}

std::string CargoPlane::category() const {
    return "CargoPlane";
}

} // namespace airline
