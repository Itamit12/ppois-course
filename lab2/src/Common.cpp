/**
 * @file Common.cpp
 * @brief Value objects: Date, Address, ContactInfo, Passport, Visa, Money, Person.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace airline {

namespace {

constexpr int kMinSupportedYear = 1900;
constexpr int kMaxSupportedYear = 2200;
constexpr int kMinMonth = 1;
constexpr int kMaxMonth = 12;
constexpr double kLatitudeLimit = 90.0;
constexpr double kLongitudeLimit = 180.0;
constexpr int kAdulthoodAge = 18;
constexpr int kSunday = 0;
constexpr int kSaturday = 6;
constexpr double kPi = 3.14159265358979323846;
constexpr double kEarthRadiusKm = 6371.0;
constexpr double kDegreesPerHalfTurn = 180.0;

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int daysInMonth(int month, int year) {
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    if (month < kMinMonth || month > kMaxMonth) {
        return 0;
    }
    return days[month - 1];
}

// Howard Hinnant's civil-date algorithms (proleptic Gregorian calendar).
long long daysFromCivil(int y, int m, int d) {
    y -= m <= 2 ? 1 : 0;
    const long long era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = static_cast<unsigned>((153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1);
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<long long>(doe) - 719468;
}

void civilFromDays(long long z, int& y, int& m, int& d) {
    z += 719468;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const int year = static_cast<int>(yoe) + static_cast<int>(era) * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned day = doy - (153 * mp + 2) / 5 + 1;
    const unsigned month = mp + (mp < 10 ? 3 : -9);
    y = year + (month <= 2 ? 1 : 0);
    m = static_cast<int>(month);
    d = static_cast<int>(day);
}

} // namespace

// ---------------------------------------------------------------------
// Date
// ---------------------------------------------------------------------

Date::Date() : day_(1), month_(1), year_(2026) {}

Date::Date(int day, int month, int year) : day_(day), month_(month), year_(year) {}

bool Date::isValid() const {
    if (year_ < kMinSupportedYear || year_ > kMaxSupportedYear ||
        month_ < kMinMonth || month_ > kMaxMonth) {
        return false;
    }
    return day_ >= 1 && day_ <= daysInMonth(month_, year_);
}

std::string Date::toString() const {
    std::ostringstream out;
    out << std::setfill('0') << std::setw(2) << day_ << '.'
        << std::setw(2) << month_ << '.' << year_;
    return out.str();
}

Date Date::addDays(int days) const {
    const long long serial = daysFromCivil(year_, month_, day_) + days;
    int y = 0;
    int m = 0;
    int d = 0;
    civilFromDays(serial, y, m, d);
    return Date(d, m, y);
}

int Date::daysBetween(const Date& other) const {
    return static_cast<int>(daysFromCivil(other.year_, other.month_, other.day_) -
                            daysFromCivil(year_, month_, day_));
}

bool Date::isBefore(const Date& other) const {
    return daysFromCivil(year_, month_, day_) <
           daysFromCivil(other.year_, other.month_, other.day_);
}

bool Date::isSameDay(const Date& other) const {
    return day_ == other.day_ && month_ == other.month_ && year_ == other.year_;
}

bool Date::isWeekend() const {
    const long long serial = daysFromCivil(year_, month_, day_);
    const int weekday = static_cast<int>(((serial + 4) % 7 + 7) % 7); // 0 = Sunday
    return weekday == kSunday || weekday == kSaturday;
}

// ---------------------------------------------------------------------
// Address
// ---------------------------------------------------------------------

Address::Address()
    : latitude_(0.0), longitude_(0.0) {}

Address::Address(std::string street, std::string city, std::string country,
                 std::string postalCode, double latitude, double longitude)
    : street_(std::move(street)), city_(std::move(city)), country_(std::move(country)),
      postalCode_(std::move(postalCode)), latitude_(latitude), longitude_(longitude) {}

std::string Address::format() const {
    std::ostringstream out;
    out << street_ << ", " << city_ << ", " << country_ << " " << postalCode_;
    return out.str();
}

double Address::distanceTo(const Address& other) const {
    const double pi = kPi;
    const double earthRadiusKm = kEarthRadiusKm;
    const double lat1 = latitude_ * pi / kDegreesPerHalfTurn;
    const double lat2 = other.latitude_ * pi / kDegreesPerHalfTurn;
    const double dLat = (other.latitude_ - latitude_) * pi / kDegreesPerHalfTurn;
    const double dLon = (other.longitude_ - longitude_) * pi / kDegreesPerHalfTurn;
    const double a = std::sin(dLat / 2) * std::sin(dLat / 2) +
                     std::cos(lat1) * std::cos(lat2) *
                     std::sin(dLon / 2) * std::sin(dLon / 2);
    return 2 * earthRadiusKm * std::atan2(std::sqrt(a), std::sqrt(1 - a));
}

bool Address::isValid() const {
    return !city_.empty() && !country_.empty() &&
           latitude_ >= -kLatitudeLimit && latitude_ <= kLatitudeLimit &&
           longitude_ >= -kLongitudeLimit && longitude_ <= kLongitudeLimit;
}

bool Address::isSameCountry(const Address& other) const {
    return country_ == other.country_;
}

// ---------------------------------------------------------------------
// ContactInfo
// ---------------------------------------------------------------------

ContactInfo::ContactInfo() = default;

ContactInfo::ContactInfo(std::string phone, std::string email, std::string emergencyPhone)
    : phone_(std::move(phone)), email_(std::move(email)),
      emergencyPhone_(std::move(emergencyPhone)) {}

bool ContactInfo::isValidEmail() const {
    const std::size_t at = email_.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email_.size()) {
        return false;
    }
    return email_.find('.', at) != std::string::npos;
}

std::string ContactInfo::maskedPhone() const {
    if (phone_.size() <= 4) {
        return "****";
    }
    return phone_.substr(0, 2) + "***" + phone_.substr(phone_.size() - 2);
}

bool ContactInfo::updateEmail(const std::string& email) {
    const std::string previous = email_;
    email_ = email;
    if (!isValidEmail()) {
        email_ = previous;
        return false;
    }
    return true;
}

bool ContactInfo::updatePhone(const std::string& phone) {
    if (phone.size() < 5) {
        return false;
    }
    phone_ = phone;
    return true;
}

// ---------------------------------------------------------------------
// Passport
// ---------------------------------------------------------------------

Passport::Passport()
    : issueDate_(1, 1, 2020), expiryDate_(1, 1, 2030) {}

Passport::Passport(std::string number, std::string issuedBy, Date issueDate,
                   Date expiryDate, std::string nationality)
    : number_(std::move(number)), issuedBy_(std::move(issuedBy)),
      issueDate_(issueDate), expiryDate_(expiryDate),
      nationality_(std::move(nationality)) {}

bool Passport::isValidOn(const Date& date) const {
    return !date.isBefore(issueDate_) && !expiryDate_.isBefore(date);
}

bool Passport::isExpired(const Date& date) const {
    return expiryDate_.isBefore(date);
}

std::string Passport::maskedNumber() const {
    if (number_.size() <= 4) {
        return "****";
    }
    return number_.substr(0, 2) + "****" + number_.substr(number_.size() - 2);
}

// ---------------------------------------------------------------------
// Visa
// ---------------------------------------------------------------------

Visa::Visa()
    : validFrom_(1, 1, 2026), validUntil_(1, 1, 2027) {}

Visa::Visa(std::string country, std::string number, Date validFrom, Date validUntil)
    : country_(std::move(country)), number_(std::move(number)),
      validFrom_(validFrom), validUntil_(validUntil) {}

bool Visa::isValidFor(const std::string& country, const Date& date) const {
    return country_ == country && !date.isBefore(validFrom_) && !validUntil_.isBefore(date);
}

void Visa::extend(int days) {
    validUntil_ = validUntil_.addDays(days);
}

bool Visa::isExpired(const Date& date) const {
    return validUntil_.isBefore(date);
}

// ---------------------------------------------------------------------
// Money
// ---------------------------------------------------------------------

Money::Money() : amount_(0.0), currency_("RUB") {}

Money::Money(double amount, std::string currency)
    : amount_(amount), currency_(std::move(currency)) {}

Money Money::add(const Money& other) const {
    return Money(amount_ + other.amount_, currency_);
}

Money Money::subtract(const Money& other) const {
    return Money(amount_ - other.amount_, currency_);
}

Money Money::convertTo(double rate, const std::string& currency) const {
    return Money(amount_ * rate, currency);
}

bool Money::isPositive() const {
    return amount_ > 0.0;
}

std::string Money::format() const {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << amount_ << " " << currency_;
    return out.str();
}

// ---------------------------------------------------------------------
// Person
// ---------------------------------------------------------------------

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
