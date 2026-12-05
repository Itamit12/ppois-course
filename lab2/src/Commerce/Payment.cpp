/**
 * @file Commerce/Payment.cpp
 * @brief Implementation of Payment.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Payment::Payment() : status_("Pending") {}

Payment::Payment(Money amount, std::string method, Date date)
    : amount_(std::move(amount)), method_(std::move(method)), status_("Pending"),
      date_(date) {}

bool Payment::process() {
    if (!amount_.isPositive()) {
        throw PaymentException("Payment amount must be positive");
    }
    if (status_ == "Completed") {
        throw PaymentException("Payment is already completed");
    }
    status_ = "Completed";
    transactionId_ = "TX-" + std::to_string(static_cast<long long>(amount_.getAmount() * kMinorUnitsPerUnit));
    return true;
}

void Payment::refund() {
    if (status_ != "Completed") {
        throw PaymentException("Only a completed payment can be refunded");
    }
    status_ = "Refunded";
}

bool Payment::isSuccessful() const {
    return status_ == "Completed";
}

void Payment::fail(const std::string& reason) {
    status_ = "Failed";
    reason_ = reason;
}

} // namespace airline
