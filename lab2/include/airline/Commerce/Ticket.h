/**
 * @file Commerce/Ticket.h
 * @brief Declaration of Ticket.
 */

#ifndef AIRLINE_COMMERCE_TICKET_H
#define AIRLINE_COMMERCE_TICKET_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Ticket for one flight segment. */
class Ticket {
public:
    Ticket();
    Ticket(Passenger* passenger, Flight* flight, Seat* seat,
           std::string travelClass, Money price);

    bool checkIn();
    void cancel();
    Money refund();
    bool changeSeat(Seat* newSeat);
    Money calculateRefund(double feePercent) const;
    bool isRefundable() const;
    void upgradeClass();

    Passenger* getPassenger() const { return passenger_; }
    Flight* getFlight() const { return flight_; }
    Seat* getSeat() const { return seat_; }
    std::string getTravelClass() const { return travelClass_; }
    Money getPrice() const { return price_; }
    std::string getStatus() const { return status_; }

private:
    Passenger* passenger_;
    Flight* flight_;
    Seat* seat_;
    std::string travelClass_;
    Money price_;
    std::string status_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_TICKET_H
