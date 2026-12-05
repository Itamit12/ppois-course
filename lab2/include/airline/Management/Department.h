/**
 * @file Management/Department.h
 * @brief Declaration of Department.
 */

#ifndef AIRLINE_MANAGEMENT_DEPARTMENT_H
#define AIRLINE_MANAGEMENT_DEPARTMENT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Structural department of the airline. */
class Department {
public:
    Department();
    Department(std::string name, double budget);

    void addEmployee(Employee* employee);
    double totalSalary() const;
    bool isOverBudget() const;
    Employee* findEmployee(const std::string& id) const;

    std::string getName() const { return name_; }
    double getBudget() const { return budget_; }
    std::vector<Employee*> getEmployees() const { return employees_; }

private:
    std::string name_;
    std::vector<Employee*> employees_;
    double budget_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_DEPARTMENT_H
