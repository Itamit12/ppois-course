/**
 * @file Operations/WeatherReport.cpp
 * @brief Implementation of WeatherReport.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

WeatherReport::WeatherReport()
    : condition_("Clear"), windSpeed_(0.0), visibility_(kDefaultVisibility),
      temperature_(kDefaultTemperature) {}

WeatherReport::WeatherReport(std::string condition, double windSpeed,
                             double visibility, double temperature, Date timestamp)
    : condition_(std::move(condition)), windSpeed_(windSpeed), visibility_(visibility),
      temperature_(temperature), timestamp_(timestamp) {}

bool WeatherReport::isSafeForLanding() const {
    return windSpeed_ < kMaxLandingWindSpeed && visibility_ >= kMinLandingVisibility && condition_ != "Storm";
}

bool WeatherReport::isSafeForTakeoff() const {
    return windSpeed_ < kMaxTakeoffWindSpeed && visibility_ >= kMinTakeoffVisibility && condition_ != "Storm";
}

int WeatherReport::severity() const {
    int level = 0;
    if (windSpeed_ > kSevereWindSpeed) {
        ++level;
    }
    if (visibility_ < kLowVisibility) {
        ++level;
    }
    if (condition_ == "Storm") {
        ++level;
    }
    return std::min(level, kMaxSeverityLevel);
}

std::string WeatherReport::describe() const {
    std::ostringstream out;
    out << condition_ << ", wind " << std::fixed << std::setprecision(1)
        << windSpeed_ << " km/h, visibility " << std::setprecision(0)
        << visibility_ << " m, " << temperature_ << " C";
    return out.str();
}

} // namespace airline
