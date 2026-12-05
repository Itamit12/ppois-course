/**
 * @file Common/Internal.h
 * @brief Constants and helpers shared by the Common translation units.
 */

#ifndef AIRLINE_COMMON_INTERNAL_H
#define AIRLINE_COMMON_INTERNAL_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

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
} // namespace airline

#endif // AIRLINE_COMMON_INTERNAL_H
