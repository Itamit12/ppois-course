/**
 * @file People/Employee.h
 * @brief Declaration of Employee.
 */

#ifndef AIRLINE_PEOPLE_EMPLOYEE_H
#define AIRLINE_PEOPLE_EMPLOYEE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"
#include "airline/Common/Person.h"

namespace airline {

/** @brief Employee of the airline. */
class Employee : public Person {
public:
    Employee();
    Employee(const Person& person, std::string employeeId, Date hireDate,
             double salary, std::string department);

    void promote(double raise);
    double calculateBonus(double percent) const;
    void terminate();
    bool isActive() const;
    int yearsOfService(const Date& today) const;

    std::string getEmployeeId() const { return employeeId_; }
    Date getHireDate() const { return hireDate_; }
    double getSalary() const { return salary_; }
    std::string getDepartment() const { return department_; }
    std::string getStatus() const { return status_; }

private:
    std::string employeeId_;
    Date hireDate_;
    double salary_;
    std::string department_;
    std::string status_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_EMPLOYEE_H
