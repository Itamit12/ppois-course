/**
 * @file test_common.cpp
 * @brief Unit tests for the common value objects: Date, Address, ContactInfo,
 *        Passport, Visa, Money and Person.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

using namespace airline;

namespace {

const Date kSummerDay(15, 6, 2026);

Passport makePassport() {
    return Passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                    "Russian");
}

ContactInfo makeContact() {
    return ContactInfo("+7-900-123-45-67", "test@example.com", "+7-900-765-43-21");
}

Person makePerson() {
    return Person("Ivan", "Petrov", Date(20, 6, 2000), makePassport(), makeContact());
}

} // namespace

// ---------------------------------------------------------------------
// Date
// ---------------------------------------------------------------------

TEST(CommonDate, DefaultConstructor) {
    const Date date;
    EXPECT_EQ(date.getDay(), 1);
    EXPECT_EQ(date.getMonth(), 1);
    EXPECT_EQ(date.getYear(), 2026);
    EXPECT_TRUE(date.isValid());
}

TEST(CommonDate, Validation) {
    EXPECT_TRUE(Date(29, 2, 2024).isValid());
    EXPECT_TRUE(Date(29, 2, 2000).isValid());
    EXPECT_FALSE(Date(29, 2, 2025).isValid());
    EXPECT_FALSE(Date(29, 2, 1900).isValid());
    EXPECT_FALSE(Date(31, 4, 2026).isValid());
    EXPECT_FALSE(Date(0, 1, 2026).isValid());
    EXPECT_FALSE(Date(1, 0, 2026).isValid());
    EXPECT_FALSE(Date(1, 13, 2026).isValid());
    EXPECT_FALSE(Date(1, 1, 1899).isValid());
    EXPECT_FALSE(Date(1, 1, 2201).isValid());
    EXPECT_TRUE(Date(31, 12, 2026).isValid());
}

TEST(CommonDate, Formatting) {
    EXPECT_EQ(Date(5, 3, 2026).toString(), "05.03.2026");
    EXPECT_EQ(Date(31, 12, 2026).toString(), "31.12.2026");
}

TEST(CommonDate, Arithmetic) {
    EXPECT_EQ(Date(28, 2, 2024).addDays(1).toString(), "29.02.2024");
    EXPECT_EQ(Date(1, 3, 2024).addDays(-1).toString(), "29.02.2024");
    EXPECT_EQ(Date(31, 12, 2025).addDays(1).toString(), "01.01.2026");
    EXPECT_EQ(Date(1, 1, 2026).addDays(-1).toString(), "31.12.2025");
    EXPECT_EQ(Date(1, 1, 2026).daysBetween(Date(31, 1, 2026)), 30);
    EXPECT_EQ(Date(31, 1, 2026).daysBetween(Date(1, 1, 2026)), -30);
    EXPECT_EQ(Date(1, 1, 2026).daysBetween(Date(1, 1, 2026)), 0);
}

TEST(CommonDate, Comparisons) {
    EXPECT_TRUE(Date(1, 1, 2026).isBefore(Date(2, 1, 2026)));
    EXPECT_FALSE(Date(2, 1, 2026).isBefore(Date(1, 1, 2026)));
    EXPECT_FALSE(Date(2, 1, 2026).isBefore(Date(2, 1, 2026)));
    EXPECT_TRUE(Date(2, 1, 2026).isSameDay(Date(2, 1, 2026)));
    EXPECT_FALSE(Date(2, 1, 2026).isSameDay(Date(3, 1, 2026)));
    EXPECT_FALSE(Date(2, 1, 2026).isSameDay(Date(2, 2, 2026)));
}

TEST(CommonDate, WeekendDetection) {
    EXPECT_TRUE(Date(3, 1, 2026).isWeekend());  // Saturday
    EXPECT_TRUE(Date(4, 1, 2026).isWeekend());  // Sunday
    EXPECT_FALSE(Date(5, 1, 2026).isWeekend()); // Monday
    EXPECT_FALSE(Date(1, 1, 2026).isWeekend()); // Thursday
}

// ---------------------------------------------------------------------
// Address
// ---------------------------------------------------------------------

TEST(CommonAddress, DefaultConstructor) {
    const Address address;
    EXPECT_EQ(address.getStreet(), "");
    EXPECT_EQ(address.getCity(), "");
    EXPECT_EQ(address.getCountry(), "");
    EXPECT_DOUBLE_EQ(address.getLatitude(), 0.0);
    EXPECT_DOUBLE_EQ(address.getLongitude(), 0.0);
    EXPECT_FALSE(address.isValid());
}

TEST(CommonAddress, FormatAndGetters) {
    const Address address("Tverskaya 1", "Moscow", "Russia", "101000", 55.7558, 37.6173);
    EXPECT_EQ(address.getStreet(), "Tverskaya 1");
    EXPECT_EQ(address.getCity(), "Moscow");
    EXPECT_EQ(address.getCountry(), "Russia");
    EXPECT_DOUBLE_EQ(address.getLatitude(), 55.7558);
    EXPECT_DOUBLE_EQ(address.getLongitude(), 37.6173);
    EXPECT_EQ(address.format(), "Tverskaya 1, Moscow, Russia 101000");
    EXPECT_TRUE(address.isValid());
}

TEST(CommonAddress, Validation) {
    EXPECT_TRUE(Address("A", "Moscow", "Russia", "1", 90.0, 180.0).isValid());
    EXPECT_TRUE(Address("A", "Moscow", "Russia", "1", -90.0, -180.0).isValid());
    EXPECT_FALSE(Address("A", "", "Russia", "1", 10.0, 10.0).isValid());
    EXPECT_FALSE(Address("A", "Moscow", "", "1", 10.0, 10.0).isValid());
    EXPECT_FALSE(Address("A", "Moscow", "Russia", "1", 90.1, 10.0).isValid());
    EXPECT_FALSE(Address("A", "Moscow", "Russia", "1", -90.1, 10.0).isValid());
    EXPECT_FALSE(Address("A", "Moscow", "Russia", "1", 10.0, 180.1).isValid());
    EXPECT_FALSE(Address("A", "Moscow", "Russia", "1", 10.0, -180.1).isValid());
}

TEST(CommonAddress, Distance) {
    const Address moscow("A", "Moscow", "Russia", "1", 55.7558, 37.6173);
    const Address spb("B", "Saint Petersburg", "Russia", "2", 59.9343, 30.3351);
    EXPECT_DOUBLE_EQ(moscow.distanceTo(moscow), 0.0);
    EXPECT_NEAR(moscow.distanceTo(spb), 634.0, 10.0);
    EXPECT_NEAR(moscow.distanceTo(spb), spb.distanceTo(moscow), 0.001);
}

TEST(CommonAddress, SameCountry) {
    const Address first("A", "Moscow", "Russia", "1", 55.0, 37.0);
    const Address second("B", "Kazan", "Russia", "2", 55.0, 49.0);
    const Address third("C", "Paris", "France", "3", 48.0, 2.0);
    EXPECT_TRUE(first.isSameCountry(second));
    EXPECT_FALSE(first.isSameCountry(third));
}

// ---------------------------------------------------------------------
// ContactInfo
// ---------------------------------------------------------------------

TEST(CommonContact, EmailValidation) {
    EXPECT_TRUE(ContactInfo("12345", "user@example.com", "").isValidEmail());
    EXPECT_FALSE(ContactInfo("12345", "userexample.com", "").isValidEmail());
    EXPECT_FALSE(ContactInfo("12345", "@example.com", "").isValidEmail());
    EXPECT_FALSE(ContactInfo("12345", "user@", "").isValidEmail());
    EXPECT_FALSE(ContactInfo("12345", "user@example", "").isValidEmail());
    EXPECT_FALSE(ContactInfo("12345", "", "").isValidEmail());
}

TEST(CommonContact, MaskedPhone) {
    EXPECT_EQ(ContactInfo("1234", "", "").maskedPhone(), "****");
    EXPECT_EQ(ContactInfo("12345", "", "").maskedPhone(), "12***45");
    EXPECT_EQ(ContactInfo("+7-900-123-45-67", "", "").maskedPhone(), "+7***67");
}

TEST(CommonContact, Updates) {
    ContactInfo contact("12345", "old@example.com", "99999");
    EXPECT_TRUE(contact.updateEmail("new@example.com"));
    EXPECT_EQ(contact.getEmail(), "new@example.com");
    EXPECT_FALSE(contact.updateEmail("broken"));
    EXPECT_EQ(contact.getEmail(), "new@example.com");
    EXPECT_FALSE(contact.updatePhone("1234"));
    EXPECT_TRUE(contact.updatePhone("+7-900-000-00-00"));
    EXPECT_EQ(contact.getPhone(), "+7-900-000-00-00");
}

TEST(CommonContact, DefaultsAndGetters) {
    const ContactInfo empty;
    EXPECT_EQ(empty.getPhone(), "");
    EXPECT_EQ(empty.getEmail(), "");
    EXPECT_EQ(empty.getEmergencyPhone(), "");

    const ContactInfo contact("+7-900-123-45-67", "test@example.com", "+7-900-765-43-21");
    EXPECT_EQ(contact.getPhone(), "+7-900-123-45-67");
    EXPECT_EQ(contact.getEmail(), "test@example.com");
    EXPECT_EQ(contact.getEmergencyPhone(), "+7-900-765-43-21");
}

// ---------------------------------------------------------------------
// Passport
// ---------------------------------------------------------------------

TEST(CommonPassport, DefaultConstructor) {
    const Passport passport;
    EXPECT_EQ(passport.getNumber(), "");
    EXPECT_EQ(passport.getNationality(), "");
    EXPECT_EQ(passport.getExpiryDate().toString(), "01.01.2030");
    EXPECT_TRUE(passport.isValidOn(Date(15, 6, 2026)));
}

TEST(CommonPassport, ValidityAndExpiry) {
    const Passport passport("4510123456", "MVD Moscow", Date(1, 1, 2020), Date(1, 1, 2030),
                            "Russian");
    EXPECT_EQ(passport.getNumber(), "4510123456");
    EXPECT_EQ(passport.getNationality(), "Russian");
    EXPECT_EQ(passport.getExpiryDate().toString(), "01.01.2030");
    EXPECT_TRUE(passport.isValidOn(Date(1, 1, 2020)));
    EXPECT_TRUE(passport.isValidOn(kSummerDay));
    EXPECT_TRUE(passport.isValidOn(Date(1, 1, 2030)));
    EXPECT_FALSE(passport.isValidOn(Date(31, 12, 2019)));
    EXPECT_FALSE(passport.isValidOn(Date(2, 1, 2030)));
    EXPECT_FALSE(passport.isExpired(Date(1, 1, 2030)));
    EXPECT_TRUE(passport.isExpired(Date(2, 1, 2030)));
}

TEST(CommonPassport, MaskedNumber) {
    const Passport longNumber("4510123456", "MVD", Date(1, 1, 2020), Date(1, 1, 2030),
                              "Russian");
    const Passport shortNumber("1234", "MVD", Date(1, 1, 2020), Date(1, 1, 2030),
                               "Russian");
    const Passport middleNumber("12345", "MVD", Date(1, 1, 2020), Date(1, 1, 2030),
                                "Russian");
    EXPECT_EQ(longNumber.maskedNumber(), "45****56");
    EXPECT_EQ(shortNumber.maskedNumber(), "****");
    EXPECT_EQ(middleNumber.maskedNumber(), "12****45");
}

// ---------------------------------------------------------------------
// Visa
// ---------------------------------------------------------------------

TEST(CommonVisa, DefaultConstructor) {
    const Visa visa;
    EXPECT_EQ(visa.getCountry(), "");
    EXPECT_EQ(visa.getNumber(), "");
    EXPECT_TRUE(visa.isValidFor("", Date(15, 6, 2026)));
}

TEST(CommonVisa, Validity) {
    const Visa visa("France", "SCH-123", Date(1, 1, 2026), Date(31, 12, 2026));
    EXPECT_EQ(visa.getCountry(), "France");
    EXPECT_EQ(visa.getNumber(), "SCH-123");
    EXPECT_TRUE(visa.isValidFor("France", Date(1, 1, 2026)));
    EXPECT_TRUE(visa.isValidFor("France", kSummerDay));
    EXPECT_TRUE(visa.isValidFor("France", Date(31, 12, 2026)));
    EXPECT_FALSE(visa.isValidFor("France", Date(31, 12, 2025)));
    EXPECT_FALSE(visa.isValidFor("France", Date(1, 1, 2027)));
    EXPECT_FALSE(visa.isValidFor("Spain", kSummerDay));
}

TEST(CommonVisa, ExtendAndExpiry) {
    Visa visa("France", "SCH-123", Date(1, 1, 2026), Date(31, 12, 2026));
    EXPECT_FALSE(visa.isExpired(Date(31, 12, 2026)));
    visa.extend(30);
    EXPECT_EQ(visa.isValidFor("France", Date(30, 1, 2027)), true);
    EXPECT_FALSE(visa.isExpired(Date(30, 1, 2027)));
    EXPECT_TRUE(visa.isExpired(Date(31, 1, 2027)));
}

// ---------------------------------------------------------------------
// Money
// ---------------------------------------------------------------------

TEST(CommonMoney, DefaultConstructor) {
    const Money money;
    EXPECT_DOUBLE_EQ(money.getAmount(), 0.0);
    EXPECT_EQ(money.getCurrency(), "RUB");
    EXPECT_FALSE(money.isPositive());
}

TEST(CommonMoney, Arithmetic) {
    const Money first(100.0, "RUB");
    const Money second(50.0, "RUB");
    EXPECT_EQ(first.getAmount(), 100.0);
    EXPECT_EQ(first.getCurrency(), "RUB");
    EXPECT_DOUBLE_EQ(first.add(second).getAmount(), 150.0);
    EXPECT_EQ(first.add(second).getCurrency(), "RUB");
    EXPECT_DOUBLE_EQ(first.subtract(second).getAmount(), 50.0);
    EXPECT_DOUBLE_EQ(second.subtract(first).getAmount(), -50.0);

    const Money converted = first.convertTo(0.011, "USD");
    EXPECT_DOUBLE_EQ(converted.getAmount(), 1.1);
    EXPECT_EQ(converted.getCurrency(), "USD");
}

TEST(CommonMoney, FormattingAndPositivity) {
    EXPECT_TRUE(Money(0.01, "USD").isPositive());
    EXPECT_FALSE(Money(0.0, "USD").isPositive());
    EXPECT_FALSE(Money(-10.0, "USD").isPositive());
    EXPECT_EQ(Money(100.0, "RUB").format(), "100.00 RUB");
    EXPECT_EQ(Money(-5.5, "USD").format(), "-5.50 USD");
    EXPECT_EQ(Money(0.0, "EUR").format(), "0.00 EUR");
}

// ---------------------------------------------------------------------
// Person
// ---------------------------------------------------------------------

TEST(CommonPerson, DefaultConstructor) {
    const Person person;
    EXPECT_EQ(person.getFirstName(), "");
    EXPECT_EQ(person.getLastName(), "");
    EXPECT_EQ(person.fullName(), " ");
    EXPECT_EQ(person.getBirthDate().toString(), "01.01.2026");
    EXPECT_EQ(person.getContact().getPhone(), "");
    EXPECT_FALSE(person.isAdult(kSummerDay));
}

TEST(CommonPerson, NameAndGetters) {
    const Person person = makePerson();
    EXPECT_EQ(person.getFirstName(), "Ivan");
    EXPECT_EQ(person.getLastName(), "Petrov");
    EXPECT_EQ(person.fullName(), "Ivan Petrov");
    EXPECT_EQ(person.getBirthDate().toString(), "20.06.2000");
    EXPECT_EQ(person.getPassport().getNumber(), "4510123456");
    EXPECT_EQ(person.getContact().getEmail(), "test@example.com");
}

TEST(CommonPerson, Age) {
    const Person person = makePerson();
    EXPECT_EQ(person.age(Date(19, 6, 2026)), 25);
    EXPECT_EQ(person.age(Date(20, 6, 2026)), 26);
    EXPECT_EQ(person.age(Date(21, 6, 2026)), 26);
    EXPECT_EQ(person.age(Date(20, 6, 2000)), 0);

    const Person newborn("Baby", "Doe", Date(31, 12, 2000), Passport(), ContactInfo());
    EXPECT_EQ(newborn.age(Date(1, 1, 2018)), 17);
}

TEST(CommonPerson, Adulthood) {
    const Person person = makePerson();
    EXPECT_TRUE(person.isAdult(Date(20, 6, 2018)));
    EXPECT_FALSE(person.isAdult(Date(19, 6, 2018)));

    const Person child("Kid", "Doe", Date(1, 1, 2015), Passport(), ContactInfo());
    EXPECT_FALSE(child.isAdult(kSummerDay));
}

TEST(CommonPerson, PassportAndContactUpdate) {
    Person person = makePerson();
    EXPECT_TRUE(person.hasValidPassport(kSummerDay));
    EXPECT_TRUE(person.hasValidPassport(Date(10, 1, 2030)));
    EXPECT_FALSE(person.hasValidPassport(Date(11, 1, 2030)));

    const ContactInfo updated("+7-900-000-00-00", "updated@example.com", "112");
    person.updateContact(updated);
    EXPECT_EQ(person.getContact().getPhone(), "+7-900-000-00-00");
    EXPECT_EQ(person.getContact().getEmail(), "updated@example.com");
    EXPECT_EQ(person.getContact().getEmergencyPhone(), "112");
}
