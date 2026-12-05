/**
 * @file Operations/NavigationSystem.h
 * @brief Declaration of NavigationSystem.
 */

#ifndef AIRLINE_OPERATIONS_NAVIGATIONSYSTEM_H
#define AIRLINE_OPERATIONS_NAVIGATIONSYSTEM_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"

namespace airline {

/** @brief On-board navigation equipment. */
class NavigationSystem {
public:
    NavigationSystem();
    NavigationSystem(std::string version, Date lastUpdate);

    void addWaypoint(int count);
    double calculateBearing(double lat1, double lon1, double lat2, double lon2) const;
    bool isOutdated(const Date& today) const;

    std::string getVersion() const { return version_; }
    Date getLastUpdate() const { return lastUpdate_; }
    int getWaypointCount() const { return waypointCount_; }

private:
    std::string version_;
    Date lastUpdate_;
    int waypointCount_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_NAVIGATIONSYSTEM_H
