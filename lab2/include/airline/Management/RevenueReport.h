/**
 * @file Management/RevenueReport.h
 * @brief Declaration of RevenueReport.
 */

#ifndef AIRLINE_MANAGEMENT_REVENUEREPORT_H
#define AIRLINE_MANAGEMENT_REVENUEREPORT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Revenue and expenses for a period. */
class RevenueReport {
public:
    RevenueReport();
    explicit RevenueReport(std::string period);

    Money profit() const;
    double margin() const;
    void addRevenue(const Money& amount);
    void addExpense(const Money& amount);

    std::string getPeriod() const { return period_; }
    Money getRevenue() const { return revenue_; }
    Money getExpenses() const { return expenses_; }

private:
    std::string period_;
    Money revenue_;
    Money expenses_;
};

} // namespace airline

#endif // AIRLINE_MANAGEMENT_REVENUEREPORT_H
