/**
 * @file People/Employee.cpp
 * @brief Implementation of Employee.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Employee::Employee() : salary_(0.0), status_("Active") {}

Employee::Employee(const Person& person, std::string employeeId, Date hireDate,
                   double salary, std::string department)
    : Person(person), employeeId_(std::move(employeeId)), hireDate_(hireDate),
      salary_(salary), department_(std::move(department)), status_("Active") {}

void Employee::promote(double raise) {
    if (raise <= 0.0) {
        throw AirlineException("Promotion raise must be positive");
    }
    salary_ += raise;
}

double Employee::calculateBonus(double percent) const {
    return salary_ * percent / kPercentScale;
}

void Employee::terminate() {
    status_ = "Terminated";
}

bool Employee::isActive() const {
    return status_ == "Active";
}

int Employee::yearsOfService(const Date& today) const {
    int result = today.getYear() - hireDate_.getYear();
    if (today.getMonth() < hireDate_.getMonth() ||
        (today.getMonth() == hireDate_.getMonth() && today.getDay() < hireDate_.getDay())) {
        --result;
    }
    return std::max(0, result);
}

} // namespace airline
