/**
 * @file Operations/Airport.cpp
 * @brief Implementation of Airport.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Airport::Airport() : international_(false) {}

Airport::Airport(std::string code, std::string name, std::string city,
                 Address address, bool international)
    : code_(std::move(code)), name_(std::move(name)), city_(std::move(city)),
      address_(std::move(address)), international_(international) {}

bool Airport::isInternational() const {
    return international_;
}

double Airport::distanceTo(const Airport& other) const {
    return address_.distanceTo(other.address_);
}

bool Airport::validateCode() const {
    if (code_.size() != 3) {
        return false;
    }
    return std::all_of(code_.begin(), code_.end(), [](unsigned char ch) {
        return std::isupper(ch) != 0;
    });
}

std::string Airport::localName() const {
    return name_ + " (" + city_ + ")";
}

} // namespace airline
