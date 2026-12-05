/**
 * @file Services/Cargo.cpp
 * @brief Implementation of Cargo.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

Cargo::Cargo()
    : weight_(0.0), volume_(0.0), dangerous_(false) {}

Cargo::Cargo(std::string id, double weight, double volume, std::string type,
             bool dangerous)
    : id_(std::move(id)), weight_(weight), volume_(volume), type_(std::move(type)),
      dangerous_(dangerous) {}

Money Cargo::calculateCost(double ratePerKg) const {
    if (!validate()) {
        throw InvalidCargoException("Cargo data is invalid");
    }
    double price = weight_ * ratePerKg + volume_ * kCargoVolumeRate;
    if (dangerous_) {
        price *= kDangerousCargoSurcharge;
    }
    return Money(price, "RUB");
}

bool Cargo::isDangerous() const {
    return dangerous_;
}

bool Cargo::validate() const {
    return !id_.empty() && weight_ > 0.0 && volume_ > 0.0 && !type_.empty();
}

std::string Cargo::describe() const {
    std::ostringstream out;
    out << "Cargo " << id_ << ": " << weight_ << " kg, " << volume_ << " m3, "
        << type_ << (dangerous_ ? ", dangerous goods" : "");
    return out.str();
}

} // namespace airline
