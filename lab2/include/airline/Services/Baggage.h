/**
 * @file Services/Baggage.h
 * @brief Declaration of Baggage.
 */

#ifndef AIRLINE_SERVICES_BAGGAGE_H
#define AIRLINE_SERVICES_BAGGAGE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Checked baggage item. */
class Baggage {
public:
    Baggage();
    Baggage(std::string tag, double weight, std::string dimensions,
            Passenger* passenger);

    bool checkWeight(double limit) const;
    bool isOverweight(double limit) const;
    Money calculateFee(double limit, double ratePerKg) const;
    void track(const std::string& status);

    std::string getTag() const { return tag_; }
    double getWeight() const { return weight_; }
    std::string getDimensions() const { return dimensions_; }
    Passenger* getPassenger() const { return passenger_; }
    std::string getStatus() const { return status_; }

private:
    std::string tag_;
    double weight_;
    std::string dimensions_;
    Passenger* passenger_;
    std::string status_;
};

} // namespace airline

#endif // AIRLINE_SERVICES_BAGGAGE_H
