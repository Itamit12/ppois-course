/**
 * @file Management/MaintenanceSchedule.cpp
 * @brief Implementation of MaintenanceSchedule.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

MaintenanceSchedule::MaintenanceSchedule()
    : aircraft_(nullptr), intervalDays_(0) {}

MaintenanceSchedule::MaintenanceSchedule(Aircraft* aircraft, int intervalDays,
                                         Date lastCheck)
    : aircraft_(aircraft), intervalDays_(intervalDays), lastCheck_(lastCheck) {}

Date MaintenanceSchedule::scheduleNext() const {
    if (aircraft_ == nullptr) {
        throw MaintenanceOverdueException("Schedule has no aircraft");
    }
    if (intervalDays_ <= 0) {
        throw MaintenanceOverdueException("Maintenance interval must be positive");
    }
    return lastCheck_.addDays(intervalDays_);
}

bool MaintenanceSchedule::isDue(const Date& today) const {
    return !today.isBefore(scheduleNext());
}

void MaintenanceSchedule::postpone(int days) {
    if (days < 0) {
        throw AirlineException("Postpone days cannot be negative");
    }
    lastCheck_ = lastCheck_.addDays(days);
}

} // namespace airline
