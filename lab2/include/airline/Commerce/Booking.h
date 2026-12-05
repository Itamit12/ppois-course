/**
 * @file Commerce/Booking.h
 * @brief Declaration of Booking.
 */

#ifndef AIRLINE_COMMERCE_BOOKING_H
#define AIRLINE_COMMERCE_BOOKING_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Booking that groups several flight segments. */
class Booking {
public:
    Booking();
    Booking(Passenger* passenger, Date createdAt);

    void addSegment(Ticket* ticket);
    void confirm();
    void cancel();
    Money totalPrice() const;
    int segmentCount() const;

    Passenger* getPassenger() const { return passenger_; }
    std::string getStatus() const { return status_; }
    std::vector<Ticket*> getTickets() const { return tickets_; }

private:
    Passenger* passenger_;
    std::vector<Ticket*> tickets_;
    std::string status_;
    Date createdAt_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_BOOKING_H
