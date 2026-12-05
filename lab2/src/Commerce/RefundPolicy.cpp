/**
 * @file Commerce/RefundPolicy.cpp
 * @brief Implementation of RefundPolicy.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

RefundPolicy::RefundPolicy() : refundable_(true), feePercent_(kDefaultRefundFeePercent), daysBefore_(1) {}

RefundPolicy::RefundPolicy(bool refundable, double feePercent, int daysBefore)
    : refundable_(refundable), feePercent_(feePercent), daysBefore_(daysBefore) {}

Money RefundPolicy::calculateRefund(const Money& amount) const {
    if (!refundable_) {
        return Money(0.0, amount.getCurrency());
    }
    const double result = amount.getAmount() * (1.0 - feePercent_ / kPercentScale);
    return Money(std::max(0.0, result), amount.getCurrency());
}

bool RefundPolicy::isEligible(const Ticket& ticket) const {
    return refundable_ && ticket.isRefundable();
}

std::string RefundPolicy::describe() const {
    std::ostringstream out;
    out << (refundable_ ? "Refundable" : "Non-refundable")
        << ", fee " << std::fixed << std::setprecision(0) << feePercent_
        << "%, at least " << daysBefore_ << " day(s) before departure";
    return out.str();
}

} // namespace airline
