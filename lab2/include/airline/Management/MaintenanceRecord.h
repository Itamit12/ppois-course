/**
 * @file Management/MaintenanceRecord.h
 * @brief Declaration of MaintenanceRecord.
 */

#ifndef AIRLINE_MANAGEMENT_MAINTENANCERECORD_H
#define AIRLINE_MANAGEMENT_MAINTENANCERECORD_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Completed or planned maintenance work. */
class MaintenanceRecord {
public:
    MaintenanceRecord();
    MaintenanceRecord(Aircraft* aircraft, Mechanic* mechanic, Date date,
                      std::string type, Money cost);

    void complete();
    Money calculateCost() const;
    bool isOverdue(const Date& today) const;
    std::string describe() const;

    Aircraft* getAircraft() const { return aircraft_; }
    Mechanic* getMechanic() const { return mechanic_; }
    Date getDate() const { return date_; }
    std::string getType() const { return type_; }
    bool isCompleted() const { return completed_; }
    Money getCost() const { return cost_; }

private:
    Aircraft* aircraft_;
    Mechanic* mechanic_;
    Date date_;
    std::string type_;
    Money cost_;
    bool completed_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_MAINTENANCERECORD_H
