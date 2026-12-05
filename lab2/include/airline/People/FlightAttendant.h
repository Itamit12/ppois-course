/**
 * @file People/FlightAttendant.h
 * @brief Declaration of FlightAttendant.
 */

#ifndef AIRLINE_PEOPLE_FLIGHTATTENDANT_H
#define AIRLINE_PEOPLE_FLIGHTATTENDANT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/People/Employee.h"

namespace airline {

/** @brief Cabin crew member. */
class FlightAttendant : public Employee {
public:
    FlightAttendant();
    FlightAttendant(const Employee& base, std::string rank);

    void addLanguage(const std::string& language);
    bool canSpeak(const std::string& language) const;
    bool assignToCabin(int cabinNumber);
    bool isSenior() const;

    std::string getRank() const { return rank_; }
    std::vector<std::string> getLanguages() const { return languages_; }

private:
    std::vector<std::string> languages_;
    std::string rank_;
    std::vector<std::string> certifications_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_FLIGHTATTENDANT_H
