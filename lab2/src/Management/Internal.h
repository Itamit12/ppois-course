/**
 * @file Management/Internal.h
 * @brief Constants and helpers shared by the Management translation units.
 */

#ifndef AIRLINE_MANAGEMENT_INTERNAL_H
#define AIRLINE_MANAGEMENT_INTERNAL_H

#include <algorithm>
#include <sstream>
#include <cctype>
#include <cmath>
#include <string>
#include <vector>

namespace airline {
namespace {

constexpr double kPrimaryHubShare = 0.5;
constexpr double kPercentScale = 100.0;
constexpr int kMaintenanceOverdueDays = 30;
constexpr int kMaxIncidentSeverity = 5;
constexpr int kCriticalIncidentSeverity = 4;
constexpr std::size_t kMinEmergencySteps = 3;
constexpr double kMaxShare = 1.0;

} // namespace
} // namespace airline

#endif // AIRLINE_MANAGEMENT_INTERNAL_H
