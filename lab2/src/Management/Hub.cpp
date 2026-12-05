/**
 * @file Management/Hub.cpp
 * @brief Implementation of Hub.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

Hub::Hub() : airport_(nullptr), share_(0.0), dailyFlights_(0) {}

Hub::Hub(Airport* airport, double share, int dailyFlights)
    : airport_(airport), share_(share), dailyFlights_(dailyFlights) {}

void Hub::increaseShare(double delta) {
    if (delta < 0.0) {
        throw AirlineException("Hub share delta cannot be negative");
    }
    share_ = std::min(kMaxShare, share_ + delta);
}

bool Hub::isPrimary() const {
    return share_ >= kPrimaryHubShare;
}

std::string Hub::describe() const {
    std::ostringstream out;
    out << (airport_ != nullptr ? airport_->getCode() : "N/A") << ": "
        << static_cast<int>(share_ * kPercentScale) << "% of traffic, "
        << dailyFlights_ << " daily flights";
    return out.str();
}

} // namespace airline
