/**
 * @file Fleet/FuelTank.h
 * @brief Declaration of FuelTank.
 */

#ifndef AIRLINE_FLEET_FUELTANK_H
#define AIRLINE_FLEET_FUELTANK_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Fuel tank of an aircraft. */
class FuelTank {
public:
    FuelTank();
    explicit FuelTank(double capacity);

    void refuel(double liters);
    double consume(double liters);
    bool isLow() const;
    double percentage() const;

    double getCapacity() const { return capacity_; }
    double getLevel() const { return level_; }

private:
    double capacity_;
    double level_;
};

} // namespace airline

#endif // AIRLINE_FLEET_FUELTANK_H
