/**
 * @file Fleet/Hangar.h
 * @brief Declaration of Hangar.
 */

#ifndef AIRLINE_FLEET_HANGAR_H
#define AIRLINE_FLEET_HANGAR_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Hangar for parking aircraft. */
class Hangar {
public:
    Hangar();
    Hangar(int number, int capacity);

    bool park(Aircraft* aircraft);
    bool release(const std::string& registration);
    bool hasSpace() const;
    double occupancy() const;

    int getNumber() const { return number_; }
    int getCapacity() const { return capacity_; }
    std::vector<Aircraft*> getAircraft() const { return aircraft_; }

private:
    int number_;
    int capacity_;
    std::vector<Aircraft*> aircraft_;
};

} // namespace airline

#endif // AIRLINE_FLEET_HANGAR_H
