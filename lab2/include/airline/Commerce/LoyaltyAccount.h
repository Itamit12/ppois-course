/**
 * @file Commerce/LoyaltyAccount.h
 * @brief Declaration of LoyaltyAccount.
 */

#ifndef AIRLINE_COMMERCE_LOYALTYACCOUNT_H
#define AIRLINE_COMMERCE_LOYALTYACCOUNT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Personal loyalty account of a passenger. */
class LoyaltyAccount {
public:
    LoyaltyAccount();
    LoyaltyAccount(Passenger* passenger, Date joinDate);

    void addMiles(int miles);
    bool redeemMiles(int miles);
    void upgradeTier();
    bool isElite() const;

    Passenger* getPassenger() const { return passenger_; }
    int getMiles() const { return miles_; }
    std::string getTier() const { return tier_; }
    Date getJoinDate() const { return joinDate_; }

private:
    Passenger* passenger_;
    int miles_;
    std::string tier_;
    Date joinDate_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_LOYALTYACCOUNT_H
