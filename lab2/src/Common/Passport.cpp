/**
 * @file Common/Passport.cpp
 * @brief Implementation of Passport.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Passport::Passport()
    : issueDate_(1, 1, 2020), expiryDate_(1, 1, 2030) {}

Passport::Passport(std::string number, std::string issuedBy, Date issueDate,
                   Date expiryDate, std::string nationality)
    : number_(std::move(number)), issuedBy_(std::move(issuedBy)),
      issueDate_(issueDate), expiryDate_(expiryDate),
      nationality_(std::move(nationality)) {}

bool Passport::isValidOn(const Date& date) const {
    return !date.isBefore(issueDate_) && !expiryDate_.isBefore(date);
}

bool Passport::isExpired(const Date& date) const {
    return expiryDate_.isBefore(date);
}

std::string Passport::maskedNumber() const {
    if (number_.size() <= 4) {
        return "****";
    }
    return number_.substr(0, 2) + "****" + number_.substr(number_.size() - 2);
}

} // namespace airline
