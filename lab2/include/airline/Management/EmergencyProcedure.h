/**
 * @file Management/EmergencyProcedure.h
 * @brief Declaration of EmergencyProcedure.
 */

#ifndef AIRLINE_MANAGEMENT_EMERGENCYPROCEDURE_H
#define AIRLINE_MANAGEMENT_EMERGENCYPROCEDURE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Checklist for an emergency situation. */
class EmergencyProcedure {
public:
    EmergencyProcedure();
    EmergencyProcedure(std::string type, int durationMinutes);

    void addStep(const std::string& step);
    std::string execute() const;
    bool isComplete() const;

    std::string getType() const { return type_; }
    std::vector<std::string> getSteps() const { return steps_; }
    int getDurationMinutes() const { return durationMinutes_; }

private:
    std::string type_;
    std::vector<std::string> steps_;
    int durationMinutes_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_EMERGENCYPROCEDURE_H
