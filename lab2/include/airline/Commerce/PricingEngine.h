/**
 * @file Commerce/PricingEngine.h
 * @brief Declaration of PricingEngine.
 */

#ifndef AIRLINE_COMMERCE_PRICINGENGINE_H
#define AIRLINE_COMMERCE_PRICINGENGINE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Calculates ticket prices from demand and fuel price. */
class PricingEngine {
public:
    PricingEngine();
    PricingEngine(double demandFactor, double fuelPrice, double taxes);

    Money calculateTicketPrice(const Flight& flight, const Fare& fare) const;
    Money applyDiscount(const Money& price, double percent) const;
    double seasonalMultiplier(int month) const;

    double getDemandFactor() const { return demandFactor_; }
    double getFuelPrice() const { return fuelPrice_; }
    double getTaxes() const { return taxes_; }

private:
    double demandFactor_;
    double fuelPrice_;
    double taxes_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_PRICINGENGINE_H
