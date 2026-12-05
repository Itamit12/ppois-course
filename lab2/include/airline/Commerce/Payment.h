/**
 * @file Commerce/Payment.h
 * @brief Declaration of Payment.
 */

#ifndef AIRLINE_COMMERCE_PAYMENT_H
#define AIRLINE_COMMERCE_PAYMENT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Date.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Payment transaction. */
class Payment {
public:
    Payment();
    Payment(Money amount, std::string method, Date date);

    bool process();
    void refund();
    bool isSuccessful() const;
    void fail(const std::string& reason);

    Money getAmount() const { return amount_; }
    std::string getMethod() const { return method_; }
    std::string getStatus() const { return status_; }
    std::string getTransactionId() const { return transactionId_; }
    std::string getReason() const { return reason_; }
    Date getDate() const { return date_; }

private:
    Money amount_;
    std::string method_;
    std::string status_;
    Date date_;
    std::string transactionId_;
    std::string reason_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_PAYMENT_H
