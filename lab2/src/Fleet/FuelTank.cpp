/**
 * @file Fleet/FuelTank.cpp
 * @brief Implementation of FuelTank.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

FuelTank::FuelTank() : capacity_(0.0), level_(0.0) {}

FuelTank::FuelTank(double capacity)
    : capacity_(std::max(0.0, capacity)), level_(std::max(0.0, capacity)) {}

void FuelTank::refuel(double liters) {
    if (liters < 0.0) {
        throw AirlineException("Refuel amount cannot be negative");
    }
    level_ = std::min(capacity_, level_ + liters);
}

double FuelTank::consume(double liters) {
    if (liters < 0.0) {
        throw AirlineException("Fuel consumption cannot be negative");
    }
    const double consumed = std::min(level_, liters);
    level_ -= consumed;
    return consumed;
}

bool FuelTank::isLow() const {
    return capacity_ > 0.0 && level_ < capacity_ * kLowFuelFraction;
}

double FuelTank::percentage() const {
    return capacity_ > 0.0 ? level_ / capacity_ * kPercentScale : 0.0;
}

} // namespace airline
