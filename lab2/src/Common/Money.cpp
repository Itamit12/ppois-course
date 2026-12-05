/**
 * @file Common/Money.cpp
 * @brief Implementation of Money.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Money::Money() : amount_(0.0), currency_("RUB") {}

Money::Money(double amount, std::string currency)
    : amount_(amount), currency_(std::move(currency)) {}

Money Money::add(const Money& other) const {
    return Money(amount_ + other.amount_, currency_);
}

Money Money::subtract(const Money& other) const {
    return Money(amount_ - other.amount_, currency_);
}

Money Money::convertTo(double rate, const std::string& currency) const {
    return Money(amount_ * rate, currency);
}

bool Money::isPositive() const {
    return amount_ > 0.0;
}

std::string Money::format() const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount_ << " " << currency_;
    return out.str();
}

} // namespace airline
