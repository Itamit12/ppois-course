/**
 * @file People/CrewAssignment.cpp
 * @brief Implementation of CrewAssignment.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

CrewAssignment::CrewAssignment()
    : crew_(nullptr), flight_(nullptr), active_(false) {}

CrewAssignment::CrewAssignment(Crew* crew, Flight* flight, std::string role,
                               Date assignedAt)
    : crew_(crew), flight_(flight), role_(std::move(role)),
      assignedAt_(assignedAt), active_(false) {}

bool CrewAssignment::confirm() {
    if (crew_ == nullptr || flight_ == nullptr) {
        throw CrewUnavailableException("Assignment has no crew or flight");
    }
    if (!crew_->isComplete()) {
        throw CrewUnavailableException("Crew is not complete");
    }
    active_ = true;
    return active_;
}

void CrewAssignment::release() {
    active_ = false;
}

bool CrewAssignment::isActive() const {
    return active_ && flight_ != nullptr && flight_->getStatus() != "Cancelled";
}

} // namespace airline
