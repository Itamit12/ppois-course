/**
 * @file Fleet/PrivateJet.cpp
 * @brief Implementation of PrivateJet.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

PrivateJet::PrivateJet() = default;

PrivateJet::PrivateJet(std::string registration, AircraftType type, int year,
                       FuelTank tank, std::string owner, std::string interiorStyle)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      owner_(std::move(owner)), interiorStyle_(std::move(interiorStyle)) {}

bool PrivateJet::isCharter() const {
    return owner_.empty() || owner_ == "Charter";
}

bool PrivateJet::bookCharter(const Passenger& passenger) {
    if (!isAvailable()) {
        throw AircraftUnavailableException("Private jet is not available");
    }
    if (!isCharter()) {
        throw BookingException("Private jet is reserved by its owner, passenger " +
                               passenger.fullName() + " cannot book it");
    }
    status_ = "Chartered";
    return true;
}

std::string PrivateJet::luxuryLevel() const {
    return interiorStyle_ == "Premium" ? "High" : "Standard";
}

std::string PrivateJet::category() const {
    return "PrivateJet";
}

} // namespace airline
