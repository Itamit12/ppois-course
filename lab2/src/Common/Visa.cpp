/**
 * @file Common/Visa.cpp
 * @brief Implementation of Visa.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Visa::Visa()
    : validFrom_(1, 1, 2026), validUntil_(1, 1, 2027) {}

Visa::Visa(std::string country, std::string number, Date validFrom, Date validUntil)
    : country_(std::move(country)), number_(std::move(number)),
      validFrom_(validFrom), validUntil_(validUntil) {}

bool Visa::isValidFor(const std::string& country, const Date& date) const {
    return country_ == country && !date.isBefore(validFrom_) && !validUntil_.isBefore(date);
}

void Visa::extend(int days) {
    validUntil_ = validUntil_.addDays(days);
}

bool Visa::isExpired(const Date& date) const {
    return validUntil_.isBefore(date);
}

} // namespace airline
