/**
 * @file Commerce/Fare.cpp
 * @brief Implementation of Fare.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Fare::Fare()
    : name_("Standard"), baggageAllowance_(kDefaultBaggageAllowance), refundable_(true) {}

Fare::Fare(std::string name, Money basePrice, double baggageAllowance,
           bool refundable, Money changeFee)
    : name_(std::move(name)), basePrice_(std::move(basePrice)),
      baggageAllowance_(baggageAllowance), refundable_(refundable),
      changeFee_(std::move(changeFee)) {}

Money Fare::calculateFor(const Flight& flight) const {
    const double seasonalPart = flight.getBasePrice() * kSeasonalFareShare;
    return basePrice_.add(Money(seasonalPart, basePrice_.getCurrency()));
}

bool Fare::isRefundable() const {
    return refundable_;
}

Money Fare::changeCost() const {
    return changeFee_;
}

std::string Fare::describe() const {
    std::ostringstream out;
    out << name_ << " fare, baggage " << std::fixed << std::setprecision(0)
        << baggageAllowance_ << " kg, "
        << (refundable_ ? "refundable" : "non-refundable")
        << ", change fee " << changeFee_.format();
    return out.str();
}

} // namespace airline
