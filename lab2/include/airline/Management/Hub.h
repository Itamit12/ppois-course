/**
 * @file Management/Hub.h
 * @brief Declaration of Hub.
 */

#ifndef AIRLINE_MANAGEMENT_HUB_H
#define AIRLINE_MANAGEMENT_HUB_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Hub airport and its share in the route network. */
class Hub {
public:
    Hub();
    Hub(Airport* airport, double share, int dailyFlights);

    void increaseShare(double delta);
    bool isPrimary() const;
    std::string describe() const;

    Airport* getAirport() const { return airport_; }
    double getShare() const { return share_; }
    int getDailyFlights() const { return dailyFlights_; }

private:
    Airport* airport_;
    double share_;
    int dailyFlights_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_HUB_H
