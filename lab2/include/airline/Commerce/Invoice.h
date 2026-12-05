/**
 * @file Commerce/Invoice.h
 * @brief Declaration of Invoice.
 */

#ifndef AIRLINE_COMMERCE_INVOICE_H
#define AIRLINE_COMMERCE_INVOICE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"

namespace airline {

/** @brief Invoice with line items and tax. */
class Invoice {
public:
    Invoice();
    Invoice(std::string number, Payment* payment, double taxRate);

    void addItem(const Money& item);
    Money subtotal() const;
    Money total() const;
    bool isPaid() const;

    std::string getNumber() const { return number_; }
    double getTaxRate() const { return taxRate_; }
    std::vector<Money> getItems() const { return items_; }

private:
    std::string number_;
    Payment* payment_;
    std::vector<Money> items_;
    double taxRate_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_INVOICE_H
