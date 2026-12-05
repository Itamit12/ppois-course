/**
 * @file Common/Address.h
 * @brief Declaration of Address.
 */

#ifndef AIRLINE_COMMON_ADDRESS_H
#define AIRLINE_COMMON_ADDRESS_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Postal address with geographic coordinates. */
class Address {
public:
    Address();
    Address(std::string street, std::string city, std::string country,
            std::string postalCode, double latitude, double longitude);

    std::string format() const;
    double distanceTo(const Address& other) const;
    bool isValid() const;
    bool isSameCountry(const Address& other) const;

    std::string getStreet() const { return street_; }
    std::string getCity() const { return city_; }
    std::string getCountry() const { return country_; }
    double getLatitude() const { return latitude_; }
    double getLongitude() const { return longitude_; }

private:
    std::string street_;
    std::string city_;
    std::string country_;
    std::string postalCode_;
    double latitude_;
    double longitude_;
};

} // namespace airline

#endif // AIRLINE_COMMON_ADDRESS_H
