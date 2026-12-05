/**
 * @file Commerce/PricingEngine.cpp
 * @brief Implementation of PricingEngine.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

PricingEngine::PricingEngine()
    : demandFactor_(kDefaultDemandFactor), fuelPrice_(kDefaultFuelPrice),
      taxes_(kDefaultTaxes) {}

PricingEngine::PricingEngine(double demandFactor, double fuelPrice, double taxes)
    : demandFactor_(demandFactor), fuelPrice_(fuelPrice), taxes_(taxes) {}

Money PricingEngine::calculateTicketPrice(const Flight& flight, const Fare& fare) const {
    const double price = flight.getBasePrice() * demandFactor_ + fuelPrice_ * kFuelPriceUnit +
                         taxes_ + fare.getBasePrice().getAmount() * kFarePriceShare;
    return Money(price, fare.getBasePrice().getCurrency());
}

Money PricingEngine::applyDiscount(const Money& price, double percent) const {
    if (percent < 0.0 || percent > kPercentScale) {
        throw PaymentException("Discount must be in range 0..100");
    }
    return Money(price.getAmount() * (1.0 - percent / kPercentScale), price.getCurrency());
}

double PricingEngine::seasonalMultiplier(int month) const {
    if (month < kMinMonth || month > kMaxMonth) {
        throw AirlineException("Month must be in range 1..12");
    }
    if (month >= kSummerStartMonth && month <= kSummerEndMonth) {
        return kPeakSummerMultiplier;
    }
    if (month == kDecemberMonth) {
        return kDecemberMultiplier;
    }
    if (month == kJanuaryMonth) {
        return kJanuaryMultiplier;
    }
    return kNeutralMultiplier;
}

} // namespace airline
