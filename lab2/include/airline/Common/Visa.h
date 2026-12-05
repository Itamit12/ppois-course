/**
 * @file Common/Visa.h
 * @brief Declaration of Visa.
 */

#ifndef AIRLINE_COMMON_VISA_H
#define AIRLINE_COMMON_VISA_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Entry visa for a specific country. */
class Visa {
public:
    Visa();
    Visa(std::string country, std::string number, Date validFrom, Date validUntil);

    bool isValidFor(const std::string& country, const Date& date) const;
    void extend(int days);
    bool isExpired(const Date& date) const;

    std::string getCountry() const { return country_; }
    std::string getNumber() const { return number_; }

private:
    std::string country_;
    std::string number_;
    Date validFrom_;
    Date validUntil_;
};

} // namespace airline

#endif // AIRLINE_COMMON_VISA_H
