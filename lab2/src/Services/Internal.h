/**
 * @file Services/Internal.h
 * @brief Constants and helpers shared by the Services translation units.
 */

#ifndef AIRLINE_SERVICES_INTERNAL_H
#define AIRLINE_SERVICES_INTERNAL_H

#include <sstream>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>

namespace airline {
namespace {

constexpr double kCargoVolumeRate = 10.0;
constexpr double kDangerousCargoSurcharge = 1.5;
constexpr double kPercentScale = 100.0;
constexpr int kPositiveRatingThreshold = 4;
constexpr int kMaxRating = 5;

} // namespace
} // namespace airline

#endif // AIRLINE_SERVICES_INTERNAL_H
