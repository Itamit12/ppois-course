/**
 * @file People/Crew.h
 * @brief Declaration of Crew.
 */

#ifndef AIRLINE_PEOPLE_CREW_H
#define AIRLINE_PEOPLE_CREW_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Flight crew (captain plus members). */
class Crew {
public:
    Crew();
    explicit Crew(int minSize);

    void addMember(Employee* member);
    bool removeMember(const std::string& employeeId);
    bool isComplete() const;
    int totalFlightHours() const;
    Employee* findMember(const std::string& employeeId) const;
    void setCaptain(Pilot* captain);

    int getMinSize() const { return minSize_; }
    Pilot* getCaptain() const { return captain_; }
    std::vector<Employee*> getMembers() const { return members_; }

private:
    std::vector<Employee*> members_;
    Pilot* captain_;
    int minSize_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_CREW_H
