/**
 * @file Common/Passport.h
 * @brief Declaration of Passport.
 */

#ifndef AIRLINE_COMMON_PASSPORT_H
#define AIRLINE_COMMON_PASSPORT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Foreign passport of a person. */
class Passport {
public:
    Passport();
    Passport(std::string number, std::string issuedBy, Date issueDate,
             Date expiryDate, std::string nationality);

    bool isValidOn(const Date& date) const;
    bool isExpired(const Date& date) const;
    std::string maskedNumber() const;

    std::string getNumber() const { return number_; }
    std::string getNationality() const { return nationality_; }
    Date getExpiryDate() const { return expiryDate_; }

private:
    std::string number_;
    std::string issuedBy_;
    Date issueDate_;
    Date expiryDate_;
    std::string nationality_;
};

} // namespace airline

#endif // AIRLINE_COMMON_PASSPORT_H
