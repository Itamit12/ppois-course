/**
 * @file People/Passenger.h
 * @brief Declaration of Passenger.
 */

#ifndef AIRLINE_PEOPLE_PASSENGER_H
#define AIRLINE_PEOPLE_PASSENGER_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Person.h"

namespace airline {

/** @brief Airline customer. */
class Passenger : public Person {
public:
    Passenger();
    Passenger(const Person& person, double baggageAllowance);

    void addMiles(int miles);
    bool redeemMiles(int miles);
    bool upgradeClass(Ticket& ticket);
    bool hasValidDocuments(const Date& date) const;
    void requestSpecialAssistance(const std::string& note);
    void linkLoyaltyAccount(LoyaltyAccount* account);

    double getBaggageAllowance() const { return baggageAllowance_; }
    std::string getPreferences() const { return preferences_; }
    LoyaltyAccount* getLoyaltyAccount() const { return loyaltyAccount_; }

private:
    LoyaltyAccount* loyaltyAccount_;
    std::string preferences_;
    double baggageAllowance_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_PASSENGER_H
