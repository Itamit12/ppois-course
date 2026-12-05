/**
 * @file People/Crew.cpp
 * @brief Implementation of Crew.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Crew::Crew() : captain_(nullptr), minSize_(kDefaultCrewSize) {}

Crew::Crew(int minSize) : captain_(nullptr), minSize_(std::max(kMinimumCrewSize, minSize)) {}

void Crew::addMember(Employee* member) {
    if (member == nullptr) {
        throw CrewUnavailableException("Cannot add a null crew member");
    }
    const bool alreadyPresent =
        std::any_of(members_.begin(), members_.end(), [member](const Employee* existing) {
            return existing->getEmployeeId() == member->getEmployeeId();
        });
    if (!alreadyPresent) {
        members_.push_back(member);
    }
}

bool Crew::removeMember(const std::string& employeeId) {
    const auto it = std::find_if(members_.begin(), members_.end(),
                                 [&employeeId](const Employee* member) {
                                     return member->getEmployeeId() == employeeId;
                                 });
    if (it == members_.end()) {
        return false;
    }
    if (captain_ != nullptr && captain_->getEmployeeId() == employeeId) {
        captain_ = nullptr;
    }
    members_.erase(it);
    return true;
}

bool Crew::isComplete() const {
    return captain_ != nullptr && static_cast<int>(members_.size()) >= minSize_;
}

int Crew::totalFlightHours() const {
    int total = 0;
    for (const Employee* member : members_) {
        const auto* pilot = dynamic_cast<const Pilot*>(member);
        if (pilot != nullptr) {
            total += pilot->getFlightHours();
        }
    }
    return total;
}

Employee* Crew::findMember(const std::string& employeeId) const {
    const auto it = std::find_if(members_.begin(), members_.end(),
                                 [&employeeId](const Employee* member) {
                                     return member->getEmployeeId() == employeeId;
                                 });
    return it == members_.end() ? nullptr : *it;
}

void Crew::setCaptain(Pilot* captain) {
    if (captain == nullptr) {
        throw CrewUnavailableException("Captain cannot be null");
    }
    captain_ = captain;
    addMember(captain);
}

} // namespace airline
