/**
 * @file Operations/Internal.h
 * @brief Constants and helpers shared by the Operations translation units.
 */

#ifndef AIRLINE_OPERATIONS_INTERNAL_H
#define AIRLINE_OPERATIONS_INTERNAL_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <string>
#include <vector>

namespace airline {
namespace {

constexpr int kMaxHour = 23;
constexpr int kMaxMinute = 59;
constexpr int kMinutesPerHour = 60;
constexpr int kMinutesPerDay = 24 * kMinutesPerHour;
constexpr double kPercentScale = 100.0;
constexpr double kDefaultCruiseAltitude = 10000.0;
constexpr double kFuelLitersPerKm = 4.2;
constexpr double kWideBodyRunwayLength = 2500.0;
constexpr double kNarrowBodyRunwayLength = 1500.0;
constexpr double kMinRunwayWidth = 30.0;
constexpr int kPassengersPerGate = 180;
constexpr double kMaxLandingWindSpeed = 40.0;
constexpr double kMinLandingVisibility = 500.0;
constexpr double kMaxTakeoffWindSpeed = 35.0;
constexpr double kMinTakeoffVisibility = 300.0;
constexpr double kSevereWindSpeed = 30.0;
constexpr double kLowVisibility = 1000.0;
constexpr int kMaxSeverityLevel = 3;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegreesPerHalfTurn = 180.0;
constexpr double kFullTurnDegrees = 360.0;
constexpr int kNavigationUpdateDays = 28;
constexpr double kDefaultVisibility = 10000.0;
constexpr double kDefaultTemperature = 20.0;

int parseTimeToMinutes(const std::string& value) {
    if (value.size() != 5 || value[2] != ':') {
        return -1;
    }
    const int hours = std::stoi(value.substr(0, 2));
    const int minutes = std::stoi(value.substr(3, 2));
    if (hours < 0 || hours > kMaxHour || minutes < 0 || minutes > kMaxMinute) {
        return -1;
    }
    return hours * kMinutesPerHour + minutes;
}

} // namespace
} // namespace airline

#endif // AIRLINE_OPERATIONS_INTERNAL_H
