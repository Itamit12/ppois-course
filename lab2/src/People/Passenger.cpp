/**
 * @file People/Passenger.cpp
 * @brief Implementation of Passenger.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Passenger::Passenger() : loyaltyAccount_(nullptr), baggageAllowance_(kDefaultBaggageAllowance) {}

Passenger::Passenger(const Person& person, double baggageAllowance)
    : Person(person), loyaltyAccount_(nullptr), baggageAllowance_(baggageAllowance) {}

void Passenger::addMiles(int miles) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    loyaltyAccount_->addMiles(miles);
}

bool Passenger::redeemMiles(int miles) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    return loyaltyAccount_->redeemMiles(miles);
}

bool Passenger::upgradeClass(Ticket& ticket) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    if (!loyaltyAccount_->redeemMiles(kUpgradeMilesCost)) {
        throw InsufficientFundsException("Not enough miles for an upgrade");
    }
    ticket.upgradeClass();
    return true;
}

bool Passenger::hasValidDocuments(const Date& date) const {
    return hasValidPassport(date);
}

void Passenger::requestSpecialAssistance(const std::string& note) {
    preferences_ = note;
}

void Passenger::linkLoyaltyAccount(LoyaltyAccount* account) {
    loyaltyAccount_ = account;
}

} // namespace airline
