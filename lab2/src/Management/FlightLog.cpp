/**
 * @file Management/FlightLog.cpp
 * @brief Implementation of FlightLog.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

FlightLog::FlightLog() : flight_(nullptr), closed_(false) {}

FlightLog::FlightLog(Flight* flight) : flight_(flight), closed_(false) {}

void FlightLog::addEntry(const std::string& entry) {
    if (closed_) {
        throw InvalidFlightException("Flight log is closed");
    }
    if (entry.empty()) {
        throw InvalidFlightException("Log entry cannot be empty");
    }
    entries_.push_back(entry);
}

void FlightLog::close() {
    if (flight_ == nullptr) {
        throw InvalidFlightException("Log has no flight");
    }
    closed_ = true;
}

int FlightLog::duration() const {
    return flight_ != nullptr ? flight_->durationMinutes() : 0;
}

std::string FlightLog::summary() const {
    std::ostringstream out;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        if (i > 0) {
            out << "; ";
        }
        out << entries_[i];
    }
    return out.str();
}

} // namespace airline
