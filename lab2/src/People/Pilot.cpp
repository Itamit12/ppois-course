/**
 * @file People/Pilot.cpp
 * @brief Implementation of Pilot.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Pilot::Pilot() : flightHours_(0), rank_("First Officer") {}

Pilot::Pilot(const Employee& base, std::string licenseNumber, int flightHours,
             std::string rank)
    : Employee(base), licenseNumber_(std::move(licenseNumber)),
      flightHours_(flightHours), rank_(std::move(rank)) {}

void Pilot::addTypeRating(const std::string& typeRating) {
    if (!typeRating.empty()) {
        typeRatings_.push_back(typeRating);
    }
}

bool Pilot::canFly(const AircraftType& type) const {
    if (licenseNumber_.empty()) {
        throw InvalidLicenseException("Pilot has no license number");
    }
    return containsIgnoreCase(typeRatings_, "ALL") ||
           containsIgnoreCase(typeRatings_, type.getModel());
}

void Pilot::addFlightHours(int hours) {
    if (hours < 0) {
        throw InvalidFlightException("Flight hours cannot be negative");
    }
    flightHours_ += hours;
}

void Pilot::upgradeRank() {
    if (rank_ == "First Officer") {
        rank_ = "Captain";
    } else if (rank_ == "Captain") {
        rank_ = "Senior Captain";
    }
}

bool Pilot::isCaptain() const {
    return rank_.find("Captain") != std::string::npos;
}

bool Pilot::renewLicense(const Date& date) {
    if (licenseNumber_.empty() || !date.isValid()) {
        throw InvalidLicenseException("Cannot renew an invalid license");
    }
    return true;
}

} // namespace airline
