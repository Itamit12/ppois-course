/**
 * @file Common/Date.h
 * @brief Declaration of Date.
 */

#ifndef AIRLINE_COMMON_DATE_H
#define AIRLINE_COMMON_DATE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Calendar date (day, month, year). */
class Date {
public:
    Date();
    Date(int day, int month, int year);

    bool isValid() const;
    std::string toString() const;
    Date addDays(int days) const;
    int daysBetween(const Date& other) const;
    bool isBefore(const Date& other) const;
    bool isSameDay(const Date& other) const;
    bool isWeekend() const;

    int getDay() const { return day_; }
    int getMonth() const { return month_; }
    int getYear() const { return year_; }

private:
    int day_;
    int month_;
    int year_;
};

} // namespace airline

#endif // AIRLINE_COMMON_DATE_H
