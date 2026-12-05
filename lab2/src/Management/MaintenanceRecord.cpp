/**
 * @file Management/MaintenanceRecord.cpp
 * @brief Implementation of MaintenanceRecord.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

MaintenanceRecord::MaintenanceRecord()
    : aircraft_(nullptr), mechanic_(nullptr), completed_(false) {}

MaintenanceRecord::MaintenanceRecord(Aircraft* aircraft, Mechanic* mechanic,
                                     Date date, std::string type, Money cost)
    : aircraft_(aircraft), mechanic_(mechanic), date_(date), type_(std::move(type)),
      cost_(std::move(cost)), completed_(false) {}

void MaintenanceRecord::complete() {
    if (aircraft_ == nullptr) {
        throw MaintenanceOverdueException("Maintenance record has no aircraft");
    }
    completed_ = true;
}

Money MaintenanceRecord::calculateCost() const {
    return cost_;
}

bool MaintenanceRecord::isOverdue(const Date& today) const {
    return !completed_ && date_.daysBetween(today) > kMaintenanceOverdueDays;
}

std::string MaintenanceRecord::describe() const {
    std::ostringstream out;
    out << type_ << " for "
        << (aircraft_ != nullptr ? aircraft_->getRegistration() : "N/A")
        << " by " << (mechanic_ != nullptr ? mechanic_->fullName() : "N/A")
        << ", cost " << cost_.format() << ", "
        << (completed_ ? "completed" : "planned");
    return out.str();
}

} // namespace airline
