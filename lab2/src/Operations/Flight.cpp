/**
 * @file Operations/Flight.cpp
 * @brief Implementation of Flight.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Flight::Flight()
    : route_(nullptr), aircraft_(nullptr), status_("Scheduled"), basePrice_(0.0),
      bookedSeats_(0), delayMinutes_(0) {}

Flight::Flight(std::string number, FlightRoute* route, Date departureDate,
               Date arrivalDate, std::string departureTime, std::string arrivalTime,
               Aircraft* aircraft, double basePrice)
    : number_(std::move(number)), route_(route), departureDate_(departureDate),
      arrivalDate_(arrivalDate), departureTime_(std::move(departureTime)),
      arrivalTime_(std::move(arrivalTime)), aircraft_(aircraft),
      status_("Scheduled"), basePrice_(basePrice), bookedSeats_(0),
      delayMinutes_(0) {}

int Flight::durationMinutes() const {
    const int departure = parseTimeToMinutes(departureTime_);
    const int arrival = parseTimeToMinutes(arrivalTime_);
    if (departure < 0 || arrival < 0) {
        return 0;
    }
    int duration = arrival - departure;
    if (duration < 0) {
        duration += kMinutesPerDay;
    }
    return duration;
}

int Flight::availableSeats() const {
    if (aircraft_ == nullptr) {
        return 0;
    }
    return std::max(0, aircraft_->getType().getSeatCapacity() - bookedSeats_);
}

void Flight::delay(int minutes) {
    if (minutes < 0) {
        throw InvalidFlightException("Delay cannot be negative");
    }
    delayMinutes_ += minutes;
    status_ = "Delayed";
}

void Flight::cancel() {
    if (status_ == "InFlight") {
        throw InvalidFlightException("Cannot cancel an in-flight flight");
    }
    status_ = "Cancelled";
}

bool Flight::boardPassenger(Passenger& passenger) {
    if (passenger.fullName().empty()) {
        throw InvalidPassengerDataException("Passenger has no name");
    }
    if (status_ == "Cancelled") {
        throw InvalidFlightException("Flight " + number_ + " is cancelled");
    }
    if (availableSeats() <= 0) {
        throw SeatUnavailableException("No seats available on flight " + number_);
    }
    ++bookedSeats_;
    return true;
}

double Flight::loadFactor() const {
    if (aircraft_ == nullptr || aircraft_->getType().getSeatCapacity() <= 0) {
        return 0.0;
    }
    return static_cast<double>(bookedSeats_) /
           aircraft_->getType().getSeatCapacity() * kPercentScale;
}

bool Flight::isDelayed() const {
    return status_ == "Delayed" || delayMinutes_ > 0;
}

double Flight::priceWithTax(double taxRate) const {
    if (taxRate < 0.0) {
        throw AirlineException("Tax rate cannot be negative");
    }
    return basePrice_ * (1.0 + taxRate / kPercentScale);
}

void Flight::setStatus(const std::string& status) {
    if (status.empty()) {
        throw InvalidFlightException("Flight status cannot be empty");
    }
    status_ = status;
}

} // namespace airline
