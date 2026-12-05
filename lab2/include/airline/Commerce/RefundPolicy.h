/**
 * @file Commerce/RefundPolicy.h
 * @brief Declaration of RefundPolicy.
 */

#ifndef AIRLINE_COMMERCE_REFUNDPOLICY_H
#define AIRLINE_COMMERCE_REFUNDPOLICY_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Refund rules applied to a ticket. */
class RefundPolicy {
public:
    RefundPolicy();
    RefundPolicy(bool refundable, double feePercent, int daysBefore);

    Money calculateRefund(const Money& amount) const;
    bool isEligible(const Ticket& ticket) const;
    std::string describe() const;

    bool isRefundable() const { return refundable_; }
    double getFeePercent() const { return feePercent_; }
    int getDaysBefore() const { return daysBefore_; }

private:
    bool refundable_;
    double feePercent_;
    int daysBefore_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_REFUNDPOLICY_H
