/**
 * @file Common/Money.h
 * @brief Declaration of Money.
 */

#ifndef AIRLINE_COMMON_MONEY_H
#define AIRLINE_COMMON_MONEY_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Monetary amount in a fixed currency. */
class Money {
public:
    Money();
    Money(double amount, std::string currency);

    Money add(const Money& other) const;
    Money subtract(const Money& other) const;
    Money convertTo(double rate, const std::string& currency) const;
    bool isPositive() const;
    std::string format() const;

    double getAmount() const { return amount_; }
    std::string getCurrency() const { return currency_; }

private:
    double amount_;
    std::string currency_;
};

} // namespace airline

#endif // AIRLINE_COMMON_MONEY_H
