/**
 * @file Fleet/Airliner.h
 * @brief Declaration of Airliner.
 */

#ifndef AIRLINE_FLEET_AIRLINER_H
#define AIRLINE_FLEET_AIRLINER_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Fleet/Aircraft.h"

namespace airline {

/** @brief Passenger aircraft with cabins and IFE. */
class Airliner : public Aircraft {
public:
    Airliner();
    Airliner(std::string registration, AircraftType type, int year, FuelTank tank,
             std::vector<std::string> cabinClasses, std::string ifeSystem);

    bool boardPassengers(int count);
    int totalSeats() const;
    int availableSeats(int booked) const;
    bool hasWifi() const;
    std::string category() const override;

    std::vector<std::string> getCabinClasses() const { return cabinClasses_; }
    std::string getIfeSystem() const { return ifeSystem_; }

private:
    std::vector<std::string> cabinClasses_;
    std::string ifeSystem_;
};

} // namespace airline

#endif // AIRLINE_FLEET_AIRLINER_H
