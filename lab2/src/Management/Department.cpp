/**
 * @file Management/Department.cpp
 * @brief Implementation of Department.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

Department::Department() : budget_(0.0) {}

Department::Department(std::string name, double budget)
    : name_(std::move(name)), budget_(budget) {}

void Department::addEmployee(Employee* employee) {
    if (employee == nullptr) {
        throw AirlineException("Cannot add a null employee to a department");
    }
    employees_.push_back(employee);
}

double Department::totalSalary() const {
    double total = 0.0;
    for (const Employee* employee : employees_) {
        total += employee->getSalary();
    }
    return total;
}

bool Department::isOverBudget() const {
    return totalSalary() > budget_;
}

Employee* Department::findEmployee(const std::string& id) const {
    const auto it = std::find_if(employees_.begin(), employees_.end(),
                                 [&id](const Employee* employee) {
                                     return employee->getEmployeeId() == id;
                                 });
    return it == employees_.end() ? nullptr : *it;
}

} // namespace airline
