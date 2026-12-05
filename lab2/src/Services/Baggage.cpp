/**
 * @file Services/Baggage.cpp
 * @brief Implementation of Baggage.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

Baggage::Baggage()
    : weight_(0.0), passenger_(nullptr), status_("Registered") {}

Baggage::Baggage(std::string tag, double weight, std::string dimensions,
                 Passenger* passenger)
    : tag_(std::move(tag)), weight_(weight), dimensions_(std::move(dimensions)),
      passenger_(passenger), status_("Registered") {}

bool Baggage::checkWeight(double limit) const {
    if (limit <= 0.0) {
        throw BaggageLimitExceededException("Baggage limit must be positive");
    }
    if (weight_ > limit) {
        throw BaggageLimitExceededException("Baggage " + tag_ + " exceeds the limit of " +
                                            std::to_string(static_cast<int>(limit)) + " kg");
    }
    return true;
}

bool Baggage::isOverweight(double limit) const {
    return weight_ > limit;
}

Money Baggage::calculateFee(double limit, double ratePerKg) const {
    if (ratePerKg < 0.0) {
        throw BaggageLimitExceededException("Fee rate cannot be negative");
    }
    const double overweight = weight_ - limit;
    return Money(overweight > 0.0 ? overweight * ratePerKg : 0.0, "RUB");
}

void Baggage::track(const std::string& status) {
    if (status.empty()) {
        throw AirlineException("Baggage status cannot be empty");
    }
    status_ = status;
}

} // namespace airline
