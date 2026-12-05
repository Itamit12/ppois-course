/**
 * @file Common/Person.cpp
 * @brief Implementation of Person.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Person::Person() = default;

Person::Person(std::string firstName, std::string lastName, Date birthDate,
               Passport passport, ContactInfo contact)
    : firstName_(std::move(firstName)), lastName_(std::move(lastName)),
      birthDate_(birthDate), passport_(std::move(passport)),
      contact_(std::move(contact)) {}

std::string Person::fullName() const {
    return firstName_ + " " + lastName_;
}

int Person::age(const Date& today) const {
    int result = today.getYear() - birthDate_.getYear();
    if (today.getMonth() < birthDate_.getMonth() ||
        (today.getMonth() == birthDate_.getMonth() && today.getDay() < birthDate_.getDay())) {
        --result;
    }
    return result;
}

bool Person::isAdult(const Date& today) const {
    return age(today) >= kAdulthoodAge;
}

void Person::updateContact(const ContactInfo& contact) {
    contact_ = contact;
}

bool Person::hasValidPassport(const Date& date) const {
    return passport_.isValidOn(date);
}

} // namespace airline
