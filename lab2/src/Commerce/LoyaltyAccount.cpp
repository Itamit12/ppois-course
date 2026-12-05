/**
 * @file Commerce/LoyaltyAccount.cpp
 * @brief Implementation of LoyaltyAccount.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

LoyaltyAccount::LoyaltyAccount() : passenger_(nullptr), miles_(0), tier_("Basic") {}

LoyaltyAccount::LoyaltyAccount(Passenger* passenger, Date joinDate)
    : passenger_(passenger), miles_(0), tier_("Basic"), joinDate_(joinDate) {}

void LoyaltyAccount::addMiles(int miles) {
    if (miles < 0) {
        throw AirlineException("Miles cannot be negative");
    }
    miles_ += miles;
    upgradeTier();
}

bool LoyaltyAccount::redeemMiles(int miles) {
    if (miles < 0) {
        throw InsufficientFundsException("Miles cannot be negative");
    }
    if (miles_ < miles) {
        return false;
    }
    miles_ -= miles;
    return true;
}

void LoyaltyAccount::upgradeTier() {
    if (miles_ >= kPlatinumMiles) {
        tier_ = "Platinum";
    } else if (miles_ >= kGoldMiles) {
        tier_ = "Gold";
    } else if (miles_ >= kSilverMiles) {
        tier_ = "Silver";
    } else {
        tier_ = "Basic";
    }
}

bool LoyaltyAccount::isElite() const {
    return tier_ == "Gold" || tier_ == "Platinum";
}

} // namespace airline
