/**
 * @file Operations/FlightSchedule.h
 * @brief Declaration of FlightSchedule.
 */

#ifndef AIRLINE_OPERATIONS_FLIGHTSCHEDULE_H
#define AIRLINE_OPERATIONS_FLIGHTSCHEDULE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Collection of flights for a season. */
class FlightSchedule {
public:
    FlightSchedule();
    explicit FlightSchedule(std::string season);

    void addFlight(Flight* flight);
    bool removeFlight(const std::string& number);
    std::vector<Flight*> findFlights(const std::string& originCode,
                                     const std::string& destinationCode) const;
    bool hasConflict(const Flight& flight) const;
    std::vector<Flight*> flightsOn(const Date& date) const;

    std::string getSeason() const { return season_; }
    std::vector<Flight*> getFlights() const { return flights_; }

private:
    std::vector<Flight*> flights_;
    std::string season_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_FLIGHTSCHEDULE_H
