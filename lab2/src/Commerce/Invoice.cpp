/**
 * @file Commerce/Invoice.cpp
 * @brief Implementation of Invoice.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Invoice::Invoice() : payment_(nullptr), taxRate_(0.0) {}

Invoice::Invoice(std::string number, Payment* payment, double taxRate)
    : number_(std::move(number)), payment_(payment), taxRate_(taxRate) {}

void Invoice::addItem(const Money& item) {
    if (item.getAmount() < 0.0) {
        throw PaymentException("Invoice item cannot be negative");
    }
    items_.push_back(item);
}

Money Invoice::subtotal() const {
    Money total(0.0, "RUB");
    for (const Money& item : items_) {
        total = total.add(item);
    }
    return total;
}

Money Invoice::total() const {
    return subtotal().convertTo(1.0 + taxRate_ / kPercentScale, subtotal().getCurrency());
}

bool Invoice::isPaid() const {
    return payment_ != nullptr && payment_->isSuccessful();
}

} // namespace airline
