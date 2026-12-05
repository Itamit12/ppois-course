/**
 * @file People/Mechanic.h
 * @brief Declaration of Mechanic.
 */

#ifndef AIRLINE_PEOPLE_MECHANIC_H
#define AIRLINE_PEOPLE_MECHANIC_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/People/Employee.h"

namespace airline {

/** @brief Aircraft maintenance technician. */
class Mechanic : public Employee {
public:
    Mechanic();
    Mechanic(const Employee& base, std::string specialization);

    void certify(const std::string& certificate);
    bool canService(const AircraftType& type) const;
    bool inspect(const Aircraft& aircraft) const;

    std::string getSpecialization() const { return specialization_; }

private:
    std::string specialization_;
    std::vector<std::string> certificates_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_MECHANIC_H
