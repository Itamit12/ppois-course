/**
 * @file People/Internal.h
 * @brief Constants and helpers shared by the People translation units.
 */

#ifndef AIRLINE_PEOPLE_INTERNAL_H
#define AIRLINE_PEOPLE_INTERNAL_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>

namespace airline {
namespace {

constexpr double kPercentScale = 100.0;
constexpr int kMinCabinNumber = 1;
constexpr int kMaxCabinNumber = 4;
constexpr double kDefaultBaggageAllowance = 23.0;
constexpr int kUpgradeMilesCost = 5000;
constexpr int kDefaultCrewSize = 2;
constexpr int kMinimumCrewSize = 1;

std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

bool containsIgnoreCase(const std::vector<std::string>& values, const std::string& needle) {
    const std::string lowered = toLowerCopy(needle);
    return std::any_of(values.begin(), values.end(), [&lowered](const std::string& value) {
        return toLowerCopy(value) == lowered;
    });
}

} // namespace
} // namespace airline

#endif // AIRLINE_PEOPLE_INTERNAL_H
