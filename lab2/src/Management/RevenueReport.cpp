/**
 * @file Management/RevenueReport.cpp
 * @brief Implementation of RevenueReport.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

#include "Internal.h"

namespace airline {

RevenueReport::RevenueReport() : period_("Current") {}

RevenueReport::RevenueReport(std::string period) : period_(std::move(period)) {}

Money RevenueReport::profit() const {
    return revenue_.subtract(expenses_);
}

double RevenueReport::margin() const {
    if (revenue_.getAmount() <= 0.0) {
        return 0.0;
    }
    return profit().getAmount() / revenue_.getAmount() * kPercentScale;
}

void RevenueReport::addRevenue(const Money& amount) {
    if (amount.getAmount() < 0.0) {
        throw PaymentException("Revenue cannot be negative");
    }
    revenue_ = revenue_.add(amount);
}

void RevenueReport::addExpense(const Money& amount) {
    if (amount.getAmount() < 0.0) {
        throw PaymentException("Expense cannot be negative");
    }
    expenses_ = expenses_.add(amount);
}

} // namespace airline
