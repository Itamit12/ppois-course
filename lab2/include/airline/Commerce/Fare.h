/**
 * @file Commerce/Fare.h
 * @brief Declaration of Fare.
 */

#ifndef AIRLINE_COMMERCE_FARE_H
#define AIRLINE_COMMERCE_FARE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Fare rules for a ticket. */
class Fare {
public:
    Fare();
    Fare(std::string name, Money basePrice, double baggageAllowance,
         bool refundable, Money changeFee);

    Money calculateFor(const Flight& flight) const;
    bool isRefundable() const;
    Money changeCost() const;
    std::string describe() const;

    std::string getName() const { return name_; }
    Money getBasePrice() const { return basePrice_; }
    double getBaggageAllowance() const { return baggageAllowance_; }

private:
    std::string name_;
    Money basePrice_;
    double baggageAllowance_;
    bool refundable_;
    Money changeFee_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_FARE_H
