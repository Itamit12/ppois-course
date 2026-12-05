/**
 * @file People/Dispatcher.h
 * @brief Declaration of Dispatcher.
 */

#ifndef AIRLINE_PEOPLE_DISPATCHER_H
#define AIRLINE_PEOPLE_DISPATCHER_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/People/Employee.h"

namespace airline {

/** @brief Flight dispatcher who releases flights. */
class Dispatcher : public Employee {
public:
    Dispatcher();
    Dispatcher(const Employee& base, std::string shift, std::string radioCallsign);

    bool assignFlight(Flight& flight, Crew& crew);
    void releaseFlight(Flight& flight);
    void handleEmergency(const IncidentReport& report);
    bool isOnShift(const std::string& shift) const;

    std::string getShift() const { return shift_; }
    std::string getRadioCallsign() const { return radioCallsign_; }

private:
    std::string shift_;
    std::string radioCallsign_;
};

} // namespace airline

#endif // AIRLINE_PEOPLE_DISPATCHER_H
