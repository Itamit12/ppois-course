/**
 * @file Operations/Flight.h
 * @brief Declaration of Flight.
 */

#ifndef AIRLINE_OPERATIONS_FLIGHT_H
#define AIRLINE_OPERATIONS_FLIGHT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Scheduled flight. */
class Flight {
public:
    Flight();
    Flight(std::string number, FlightRoute* route, Date departureDate,
           Date arrivalDate, std::string departureTime, std::string arrivalTime,
           Aircraft* aircraft, double basePrice);

    int durationMinutes() const;
    int availableSeats() const;
    void delay(int minutes);
    void cancel();
    bool boardPassenger(Passenger& passenger);
    double loadFactor() const;
    bool isDelayed() const;
    double priceWithTax(double taxRate) const;
    void setStatus(const std::string& status);

    std::string getNumber() const { return number_; }
    FlightRoute* getRoute() const { return route_; }
    Date getDepartureDate() const { return departureDate_; }
    Date getArrivalDate() const { return arrivalDate_; }
    std::string getDepartureTime() const { return departureTime_; }
    std::string getArrivalTime() const { return arrivalTime_; }
    Aircraft* getAircraft() const { return aircraft_; }
    std::string getStatus() const { return status_; }
    double getBasePrice() const { return basePrice_; }
    int getBookedSeats() const { return bookedSeats_; }
    int getDelayMinutes() const { return delayMinutes_; }

private:
    std::string number_;
    FlightRoute* route_;
    Date departureDate_;
    Date arrivalDate_;
    std::string departureTime_;
    std::string arrivalTime_;
    Aircraft* aircraft_;
    std::string status_;
    double basePrice_;
    int bookedSeats_;
    int delayMinutes_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_FLIGHT_H
