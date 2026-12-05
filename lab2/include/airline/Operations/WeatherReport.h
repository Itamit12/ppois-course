/**
 * @file Operations/WeatherReport.h
 * @brief Declaration of WeatherReport.
 */

#ifndef AIRLINE_OPERATIONS_WEATHERREPORT_H
#define AIRLINE_OPERATIONS_WEATHERREPORT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Weather conditions for departure and landing. */
class WeatherReport {
public:
    WeatherReport();
    WeatherReport(std::string condition, double windSpeed, double visibility,
                  double temperature, Date timestamp);

    bool isSafeForLanding() const;
    bool isSafeForTakeoff() const;
    int severity() const;
    std::string describe() const;

    std::string getCondition() const { return condition_; }
    double getWindSpeed() const { return windSpeed_; }
    double getVisibility() const { return visibility_; }
    double getTemperature() const { return temperature_; }
    Date getTimestamp() const { return timestamp_; }

private:
    std::string condition_;
    double windSpeed_;
    double visibility_;
    double temperature_;
    Date timestamp_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_WEATHERREPORT_H
