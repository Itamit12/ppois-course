/**
 * @file Commerce/Booking.cpp
 * @brief Implementation of Booking.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Booking::Booking() : passenger_(nullptr), status_("Draft") {}

Booking::Booking(Passenger* passenger, Date createdAt)
    : passenger_(passenger), status_("Draft"), createdAt_(createdAt) {}

void Booking::addSegment(Ticket* ticket) {
    if (ticket == nullptr) {
        throw BookingException("Cannot add a null ticket to a booking");
    }
    if (std::find(tickets_.begin(), tickets_.end(), ticket) != tickets_.end()) {
        throw DuplicateBookingException("Ticket is already present in the booking");
    }
    tickets_.push_back(ticket);
}

void Booking::confirm() {
    if (tickets_.empty()) {
        throw BookingException("Booking has no segments");
    }
    status_ = "Confirmed";
}

void Booking::cancel() {
    for (Ticket* ticket : tickets_) {
        ticket->cancel();
    }
    status_ = "Cancelled";
}

Money Booking::totalPrice() const {
    if (tickets_.empty()) {
        return Money(0.0, "RUB");
    }
    Money total(0.0, tickets_.front()->getPrice().getCurrency());
    for (const Ticket* ticket : tickets_) {
        total = total.add(ticket->getPrice());
    }
    return total;
}

int Booking::segmentCount() const {
    return static_cast<int>(tickets_.size());
}

} // namespace airline
