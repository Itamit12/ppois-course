/**
 * @file Common/Address.cpp
 * @brief Implementation of Address.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Address::Address()
    : latitude_(0.0), longitude_(0.0) {}

Address::Address(std::string street, std::string city, std::string country,
                 std::string postalCode, double latitude, double longitude)
    : street_(std::move(street)), city_(std::move(city)), country_(std::move(country)),
      postalCode_(std::move(postalCode)), latitude_(latitude), longitude_(longitude) {}

std::string Address::format() const {
    std::ostringstream out;
    out << street_ << ", " << city_ << ", " << country_ << " " << postalCode_;
    return out.str();
}

double Address::distanceTo(const Address& other) const {
    const double pi = kPi;
    const double earthRadiusKm = kEarthRadiusKm;
    const double lat1 = latitude_ * pi / kDegreesPerHalfTurn;
    const double lat2 = other.latitude_ * pi / kDegreesPerHalfTurn;
    const double dLat = (other.latitude_ - latitude_) * pi / kDegreesPerHalfTurn;
    const double dLon = (other.longitude_ - longitude_) * pi / kDegreesPerHalfTurn;
    const double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                     std::cos(lat1) * std::cos(lat2) *
                     std::sin(dLon / 2) * std::sin(dLon / 2);
    return 2 * earthRadiusKm * std::atan2(std::sqrt(a), std::sqrt(1 - a));
}

bool Address::isValid() const {
    return !city_.empty() && !country_.empty() &&
           latitude_ >= -kLatitudeLimit && latitude_ <= kLatitudeLimit &&
           longitude_ >= -kLongitudeLimit && longitude_ <= kLongitudeLimit;
}

bool Address::isSameCountry(const Address& other) const {
    return country_ == other.country_;
}

} // namespace airline
