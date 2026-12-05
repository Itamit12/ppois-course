/**
 * @file Common/Person.h
 * @brief Declaration of Person.
 */

#ifndef AIRLINE_COMMON_PERSON_H
#define AIRLINE_COMMON_PERSON_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"
#include "airline/Common/Passport.h"
#include "airline/Common/ContactInfo.h"

namespace airline {

/** @brief Base class for every human in the domain. */
class Person {
public:
    Person();
    Person(std::string firstName, std::string lastName, Date birthDate,
           Passport passport, ContactInfo contact);
    virtual ~Person() = default;

    std::string fullName() const;
    int age(const Date& today) const;
    bool isAdult(const Date& today) const;
    void updateContact(const ContactInfo& contact);
    bool hasValidPassport(const Date& date) const;

    std::string getFirstName() const { return firstName_; }
    std::string getLastName() const { return lastName_; }
    Date getBirthDate() const { return birthDate_; }
    Passport getPassport() const { return passport_; }
    ContactInfo getContact() const { return contact_; }

private:
    std::string firstName_;
    std::string lastName_;
    Date birthDate_;
    Passport passport_;
    ContactInfo contact_;
};

} // namespace airline

#endif // AIRLINE_COMMON_PERSON_H
