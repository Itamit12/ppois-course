/**
 * @file Commerce/Seat.h
 * @brief Declaration of Seat.
 */

#ifndef AIRLINE_COMMERCE_SEAT_H
#define AIRLINE_COMMERCE_SEAT_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Seat inside an aircraft cabin. */
class Seat {
public:
    Seat();
    Seat(std::string number, int row, char letter, std::string travelClass,
         bool extraLegroom);

    void reserve();
    void release();
    bool isWindow() const;
    double priceMultiplier() const;

    std::string getNumber() const { return number_; }
    int getRow() const { return row_; }
    char getLetter() const { return letter_; }
    std::string getTravelClass() const { return travelClass_; }
    bool isAvailable() const { return available_; }
    bool hasExtraLegroom() const { return extraLegroom_; }

private:
    std::string number_;
    int row_;
    char letter_;
    std::string travelClass_;
    bool available_;
    bool extraLegroom_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_SEAT_H
