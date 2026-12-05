/**
 * @file Management/EmergencyProcedure.cpp
 * @brief Implementation of EmergencyProcedure.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

EmergencyProcedure::EmergencyProcedure() : durationMinutes_(0) {}

EmergencyProcedure::EmergencyProcedure(std::string type, int durationMinutes)
    : type_(std::move(type)), durationMinutes_(durationMinutes) {}

void EmergencyProcedure::addStep(const std::string& step) {
    if (step.empty()) {
        throw AirlineException("Emergency step cannot be empty");
    }
    steps_.push_back(step);
}

std::string EmergencyProcedure::execute() const {
    if (steps_.empty()) {
        throw AirlineException("Emergency procedure has no steps");
    }
    std::ostringstream out;
    for (std::size_t i = 0; i < steps_.size(); ++i) {
        if (i > 0) {
            out << " -> ";
        }
        out << steps_[i];
    }
    return out.str();
}

bool EmergencyProcedure::isComplete() const {
    return steps_.size() >= kMinEmergencySteps;
}

} // namespace airline
