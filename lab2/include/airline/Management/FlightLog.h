/**
 * @file Management/FlightLog.h
 * @brief Declaration of FlightLog.
 */

#ifndef AIRLINE_MANAGEMENT_FLIGHTLOG_H
#define AIRLINE_MANAGEMENT_FLIGHTLOG_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Operational log of a flight. */
class FlightLog {
public:
    FlightLog();
    explicit FlightLog(Flight* flight);

    void addEntry(const std::string& entry);
    void close();
    int duration() const;
    std::string summary() const;

    Flight* getFlight() const { return flight_; }
    std::vector<std::string> getEntries() const { return entries_; }
    bool isClosed() const { return closed_; }

private:
    Flight* flight_;
    std::vector<std::string> entries_;
    bool closed_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_FLIGHTLOG_H
