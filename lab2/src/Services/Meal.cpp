/**
 * @file Services/Meal.cpp
 * @brief Implementation of Meal.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

Meal::Meal() : calories_(0), vegetarian_(false) {}

Meal::Meal(std::string type, Money price, int calories, bool vegetarian)
    : type_(std::move(type)), price_(std::move(price)), calories_(calories),
      vegetarian_(vegetarian) {}

bool Meal::isVegetarian() const {
    return vegetarian_;
}

std::string Meal::describe() const {
    std::ostringstream out;
    out << type_ << (vegetarian_ ? " (vegetarian)" : "") << ", " << calories_ << " kcal";
    return out.str();
}

Money Meal::priceWithTax(double taxRate) const {
    if (taxRate < 0.0) {
        throw AirlineException("Tax rate cannot be negative");
    }
    return price_.convertTo(1.0 + taxRate / kPercentScale, price_.getCurrency());
}

} // namespace airline
