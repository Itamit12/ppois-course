/**
 * @file Fleet/AircraftType.cpp
 * @brief Implementation of AircraftType.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

AircraftType::AircraftType()
    : seatCapacity_(0), maxRange_(0.0), fuelBurnPerKm_(0.0) {}

AircraftType::AircraftType(std::string manufacturer, std::string model,
                           int seatCapacity, double maxRange, double fuelBurnPerKm)
    : manufacturer_(std::move(manufacturer)), model_(std::move(model)),
      seatCapacity_(seatCapacity), maxRange_(maxRange), fuelBurnPerKm_(fuelBurnPerKm) {}

bool AircraftType::canReach(double distance) const {
    return distance >= 0.0 && distance <= maxRange_;
}

double AircraftType::estimateFuel(double distance) const {
    return distance > 0.0 ? distance * fuelBurnPerKm_ : 0.0;
}

bool AircraftType::isWideBody() const {
    return seatCapacity_ > kWideBodySeatThreshold;
}

bool AircraftType::validate() const {
    return !manufacturer_.empty() && !model_.empty() && seatCapacity_ > 0 &&
           maxRange_ > 0.0 && fuelBurnPerKm_ > 0.0;
}

} // namespace airline
