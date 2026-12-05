/**
 * @file Services/CustomerFeedback.cpp
 * @brief Implementation of CustomerFeedback.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

CustomerFeedback::CustomerFeedback() : passenger_(nullptr), rating_(0) {}

CustomerFeedback::CustomerFeedback(Passenger* passenger, int rating, std::string comment)
    : passenger_(passenger), rating_(rating), comment_(std::move(comment)) {}

bool CustomerFeedback::isPositive() const {
    return rating_ >= kPositiveRatingThreshold;
}

bool CustomerFeedback::escalate() {
    if (rating_ >= kPositiveRatingThreshold) {
        return false;
    }
    comment_ = "[ESCALATED] " + comment_;
    return true;
}

std::string CustomerFeedback::summary() const {
    std::ostringstream out;
    out << "Rating " << rating_ << "/" << kMaxRating << ": " << comment_;
    return out.str();
}

} // namespace airline
