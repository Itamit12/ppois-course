/**
 * @file People/Pilot.h
 * @brief Declaration of Pilot.
 */

#ifndef AIRLINE_PEOPLE_PILOT_H
#define AIRLINE_PEOPLE_PILOT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/People/Employee.h"

namespace airline {

/** @brief Pilot with type ratings and flight hours. */
class Pilot : public Employee {
public:
    Pilot();
    Pilot(const Employee& base, std::string licenseNumber, int flightHours,
          std::string rank);

    bool canFly(const AircraftType& type) const;
    void addTypeRating(const std::string& typeRating);
    void addFlightHours(int hours);
    void upgradeRank();
    bool isCaptain() const;
    bool renewLicense(const Date& date);

    std::string getLicenseNumber() const { return licenseNumber_; }
    int getFlightHours() const { return flightHours_; }
    std::string getRank() const { return rank_; }

private:
    std::string licenseNumber_;
    int flightHours_;
    std::string rank_;
    std::vector<std::string> typeRatings_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_PILOT_H
