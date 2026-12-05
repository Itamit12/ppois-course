/**
 * @file People/FlightAttendant.cpp
 * @brief Implementation of FlightAttendant.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

FlightAttendant::FlightAttendant() : rank_("Junior") {}

FlightAttendant::FlightAttendant(const Employee& base, std::string rank)
    : Employee(base), rank_(std::move(rank)) {}

void FlightAttendant::addLanguage(const std::string& language) {
    if (language.empty()) {
        throw InvalidPassengerDataException("Language cannot be empty");
    }
    if (!containsIgnoreCase(languages_, language)) {
        languages_.push_back(language);
    }
}

bool FlightAttendant::canSpeak(const std::string& language) const {
    return containsIgnoreCase(languages_, language);
}

bool FlightAttendant::assignToCabin(int cabinNumber) {
    if (cabinNumber < kMinCabinNumber || cabinNumber > kMaxCabinNumber) {
        throw InvalidFlightException("Cabin number must be in range 1..4");
    }
    certifications_.push_back("Cabin-" + std::to_string(cabinNumber));
    return true;
}

bool FlightAttendant::isSenior() const {
    return rank_ == "Senior" || rank_ == "Purser";
}

} // namespace airline
