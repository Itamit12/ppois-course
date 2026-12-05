/**
 * @file Commerce/Ticket.cpp
 * @brief Implementation of Ticket.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Ticket::Ticket()
    : passenger_(nullptr), flight_(nullptr), seat_(nullptr),
      travelClass_("Economy"), status_("Booked") {}

Ticket::Ticket(Passenger* passenger, Flight* flight, Seat* seat,
               std::string travelClass, Money price)
    : passenger_(passenger), flight_(flight), seat_(seat),
      travelClass_(std::move(travelClass)), price_(std::move(price)),
      status_("Booked") {}

bool Ticket::checkIn() {
    if (status_ == "Cancelled" || status_ == "Used") {
        throw BookingException("Cannot check in a ticket with status " + status_);
    }
    if (flight_ == nullptr) {
        throw BookingException("Ticket has no flight");
    }
    status_ = "CheckedIn";
    return true;
}

void Ticket::cancel() {
    if (status_ == "Used") {
        throw BookingException("A used ticket cannot be cancelled");
    }
    status_ = "Cancelled";
}

Money Ticket::refund() {
    if (!isRefundable()) {
        throw BookingException("Ticket is not refundable");
    }
    status_ = "Refunded";
    return calculateRefund(kDefaultRefundFeePercent);
}

bool Ticket::changeSeat(Seat* newSeat) {
    if (newSeat == nullptr) {
        throw SeatUnavailableException("New seat is null");
    }
    if (!newSeat->isAvailable()) {
        throw SeatUnavailableException("Seat " + newSeat->getNumber() + " is occupied");
    }
    if (seat_ != nullptr) {
        seat_->release();
    }
    newSeat->reserve();
    seat_ = newSeat;
    return true;
}

Money Ticket::calculateRefund(double feePercent) const {
    if (feePercent < 0.0 || feePercent > kPercentScale) {
        throw BookingException("Refund fee must be in range 0..100");
    }
    const double amount = price_.getAmount() * (1.0 - feePercent / kPercentScale);
    return Money(std::max(0.0, amount), price_.getCurrency());
}

bool Ticket::isRefundable() const {
    return status_ != "Used" && status_ != "Cancelled" && status_ != "Refunded";
}

void Ticket::upgradeClass() {
    if (travelClass_ == "Economy") {
        travelClass_ = "Comfort";
    } else if (travelClass_ == "Comfort") {
        travelClass_ = "Business";
    } else {
        travelClass_ = "First";
    }
    price_ = price_.convertTo(kClassUpgradeMultiplier, price_.getCurrency());
}

} // namespace airline
