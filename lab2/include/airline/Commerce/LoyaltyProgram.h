/**
 * @file Commerce/LoyaltyProgram.h
 * @brief Declaration of LoyaltyProgram.
 */

#ifndef AIRLINE_COMMERCE_LOYALTYPROGRAM_H
#define AIRLINE_COMMERCE_LOYALTYPROGRAM_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Airline loyalty program. */
class LoyaltyProgram {
public:
    LoyaltyProgram();
    LoyaltyProgram(std::string name, std::vector<std::string> tiers,
                   double milesPerDollar);

    int accrueMiles(double amount) const;
    Money redeemMiles(int miles) const;
    std::string tierFor(int miles) const;
    double calculateDiscount(int miles) const;

    std::string getName() const { return name_; }
    std::vector<std::string> getTiers() const { return tiers_; }
    double getMilesPerDollar() const { return milesPerDollar_; }

private:
    std::string name_;
    std::vector<std::string> tiers_;
    double milesPerDollar_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_LOYALTYPROGRAM_H
