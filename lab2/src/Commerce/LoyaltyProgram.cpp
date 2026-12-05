/**
 * @file Commerce/LoyaltyProgram.cpp
 * @brief Implementation of LoyaltyProgram.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

LoyaltyProgram::LoyaltyProgram()
    : name_("SkyMiles"), tiers_{"Basic", "Silver", "Gold", "Platinum"},
      milesPerDollar_(kDefaultMilesPerDollar) {}

LoyaltyProgram::LoyaltyProgram(std::string name, std::vector<std::string> tiers,
                               double milesPerDollar)
    : name_(std::move(name)), tiers_(std::move(tiers)),
      milesPerDollar_(milesPerDollar) {}

int LoyaltyProgram::accrueMiles(double amount) const {
    if (amount < 0.0) {
        throw AirlineException("Amount cannot be negative");
    }
    return static_cast<int>(amount * milesPerDollar_);
}

Money LoyaltyProgram::redeemMiles(int miles) const {
    if (miles < 0) {
        throw InsufficientFundsException("Miles cannot be negative");
    }
    return Money(miles / kMilesPerCurrencyUnit, "RUB");
}

std::string LoyaltyProgram::tierFor(int miles) const {
    if (miles >= kPlatinumMiles) {
        return "Platinum";
    }
    if (miles >= kGoldMiles) {
        return "Gold";
    }
    if (miles >= kSilverMiles) {
        return "Silver";
    }
    return "Basic";
}

double LoyaltyProgram::calculateDiscount(int miles) const {
    const std::string tier = tierFor(miles);
    if (tier == "Platinum") {
        return kPlatinumDiscount;
    }
    if (tier == "Gold") {
        return kGoldDiscount;
    }
    if (tier == "Silver") {
        return kSilverDiscount;
    }
    return 0.0;
}

} // namespace airline
