/**
 * @file Management/MaintenanceSchedule.h
 * @brief Declaration of MaintenanceSchedule.
 */

#ifndef AIRLINE_MANAGEMENT_MAINTENANCESCHEDULE_H
#define AIRLINE_MANAGEMENT_MAINTENANCESCHEDULE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief Recurring maintenance schedule of an aircraft. */
class MaintenanceSchedule {
public:
    MaintenanceSchedule();
    MaintenanceSchedule(Aircraft* aircraft, int intervalDays, Date lastCheck);

    Date scheduleNext() const;
    bool isDue(const Date& today) const;
    void postpone(int days);

    Aircraft* getAircraft() const { return aircraft_; }
    int getIntervalDays() const { return intervalDays_; }
    Date getLastCheck() const { return lastCheck_; }

private:
    Aircraft* aircraft_;
    int intervalDays_;
    Date lastCheck_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_MAINTENANCESCHEDULE_H
