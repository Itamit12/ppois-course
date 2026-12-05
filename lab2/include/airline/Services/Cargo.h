/**
 * @file Services/Cargo.h
 * @brief Declaration of Cargo.
 */

#ifndef AIRLINE_SERVICES_CARGO_H
#define AIRLINE_SERVICES_CARGO_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Air cargo shipment. */
class Cargo {
public:
    Cargo();
    Cargo(std::string id, double weight, double volume, std::string type,
          bool dangerous);

    Money calculateCost(double ratePerKg) const;
    bool isDangerous() const;
    bool validate() const;
    std::string describe() const;

    std::string getId() const { return id_; }
    double getWeight() const { return weight_; }
    double getVolume() const { return volume_; }
    std::string getType() const { return type_; }

private:
    std::string id_;
    double weight_;
    double volume_;
    std::string type_;
    bool dangerous_;
};

} // namespace airline

#endif // AIRLINE_SERVICES_CARGO_H
