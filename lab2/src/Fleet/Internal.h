/**
 * @file Fleet/Internal.h
 * @brief Constants and helpers shared by the Fleet translation units.
 */

#ifndef AIRLINE_FLEET_INTERNAL_H
#define AIRLINE_FLEET_INTERNAL_H

#include <algorithm>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>

namespace airline {
namespace {

constexpr int kWideBodySeatThreshold = 250;
constexpr double kLowFuelFraction = 0.2;
constexpr double kPercentScale = 100.0;
constexpr int kEngineOverhaulHours = 20000;

} // namespace
} // namespace airline

#endif // AIRLINE_FLEET_INTERNAL_H
