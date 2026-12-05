/**
 * @file Fleet/PrivateJet.h
 * @brief Declaration of PrivateJet.
 */

#ifndef AIRLINE_FLEET_PRIVATEJET_H
#define AIRLINE_FLEET_PRIVATEJET_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Fleet/Aircraft.h"

namespace airline {

/** @brief Business jet available for charter. */
class PrivateJet : public Aircraft {
public:
    PrivateJet();
    PrivateJet(std::string registration, AircraftType type, int year, FuelTank tank,
               std::string owner, std::string interiorStyle);

    bool isCharter() const;
    bool bookCharter(const Passenger& passenger);
    std::string luxuryLevel() const;
    std::string category() const override;

    std::string getOwner() const { return owner_; }
    std::string getInteriorStyle() const { return interiorStyle_; }

private:
    std::string owner_;
    std::string interiorStyle_;
};

} // namespace airline

#endif // AIRLINE_FLEET_PRIVATEJET_H
