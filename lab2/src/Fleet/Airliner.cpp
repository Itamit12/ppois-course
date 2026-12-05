/**
 * @file Fleet/Airliner.cpp
 * @brief Implementation of Airliner.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Airliner::Airliner() = default;

Airliner::Airliner(std::string registration, AircraftType type, int year,
                   FuelTank tank, std::vector<std::string> cabinClasses,
                   std::string ifeSystem)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      cabinClasses_(std::move(cabinClasses)), ifeSystem_(std::move(ifeSystem)) {}

bool Airliner::boardPassengers(int count) {
    if (count < 0) {
        throw InvalidPassengerDataException("Passenger count cannot be negative");
    }
    if (count > totalSeats()) {
        throw SeatUnavailableException("Not enough seats on " + getRegistration());
    }
    return true;
}

int Airliner::totalSeats() const {
    return getType().getSeatCapacity();
}

int Airliner::availableSeats(int booked) const {
    return std::max(0, totalSeats() - booked);
}

bool Airliner::hasWifi() const {
    std::string system = ifeSystem_;
    std::transform(system.begin(), system.end(), system.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return !system.empty() && system != "none";
}

std::string Airliner::category() const {
    return "Airliner";
}

} // namespace airline
