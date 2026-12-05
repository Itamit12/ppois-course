/**
 * @file Common/Date.cpp
 * @brief Implementation of Date.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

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

} // namespace airline
