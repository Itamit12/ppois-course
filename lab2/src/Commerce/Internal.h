/**
 * @file Commerce/Internal.h
 * @brief Constants and helpers shared by the Commerce translation units.
 */

#ifndef AIRLINE_COMMERCE_INTERNAL_H
#define AIRLINE_COMMERCE_INTERNAL_H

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
constexpr double kPercentScale = 100.0;
constexpr double kFirstClassMultiplier = 2.5;
constexpr double kBusinessClassMultiplier = 1.8;
constexpr double kComfortClassMultiplier = 1.3;
constexpr double kExtraLegroomSurcharge = 0.1;
constexpr double kDefaultRefundFeePercent = 10.0;
constexpr double kClassUpgradeMultiplier = 1.3;
constexpr int kBoardingWindowMinutes = 30;
constexpr double kDefaultBaggageAllowance = 23.0;
constexpr double kSeasonalFareShare = 0.1;
constexpr long long kMinorUnitsPerUnit = 100;
constexpr double kMilesPerCurrencyUnit = 100.0;
constexpr int kPlatinumMiles = 100000;
constexpr int kGoldMiles = 50000;
constexpr int kSilverMiles = 20000;
constexpr double kPlatinumDiscount = 15.0;
constexpr double kGoldDiscount = 10.0;
constexpr double kSilverDiscount = 5.0;
constexpr double kFuelPriceUnit = 100.0;
constexpr double kFarePriceShare = 0.1;
constexpr int kMinMonth = 1;
constexpr int kMaxMonth = 12;
constexpr int kSummerStartMonth = 6;
constexpr int kSummerEndMonth = 8;
constexpr int kDecemberMonth = 12;
constexpr int kJanuaryMonth = 1;
constexpr double kPeakSummerMultiplier = 1.3;
constexpr double kDecemberMultiplier = 1.2;
constexpr double kJanuaryMultiplier = 0.9;
constexpr double kNeutralMultiplier = 1.0;
constexpr double kDefaultDemandFactor = 1.0;
constexpr double kDefaultFuelPrice = 0.8;
constexpr double kDefaultTaxes = 500.0;
constexpr double kDefaultMilesPerDollar = 10.0;

int parseClock(const std::string& value) {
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

std::string lowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

} // namespace
} // namespace airline

#endif // AIRLINE_COMMERCE_INTERNAL_H
