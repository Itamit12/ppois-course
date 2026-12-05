/**
 * @file Operations/Airport.h
 * @brief Declaration of Airport.
 */

#ifndef AIRLINE_OPERATIONS_AIRPORT_H
#define AIRLINE_OPERATIONS_AIRPORT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Address.h"

namespace airline {

/** @brief Airport with an IATA code and address. */
class Airport {
public:
    Airport();
    Airport(std::string code, std::string name, std::string city,
            Address address, bool international);

    bool isInternational() const;
    double distanceTo(const Airport& other) const;
    bool validateCode() const;
    std::string localName() const;

    std::string getCode() const { return code_; }
    std::string getName() const { return name_; }
    std::string getCity() const { return city_; }
    Address getAddress() const { return address_; }

private:
    std::string code_;
    std::string name_;
    std::string city_;
    Address address_;
    bool international_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_AIRPORT_H
