/**
 * @file Commerce/Seat.cpp
 * @brief Implementation of Seat.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Seat::Seat()
    : row_(0), letter_('A'), travelClass_("Economy"), available_(true),
      extraLegroom_(false) {}

Seat::Seat(std::string number, int row, char letter, std::string travelClass,
           bool extraLegroom)
    : number_(std::move(number)), row_(row), letter_(letter),
      travelClass_(std::move(travelClass)), available_(true),
      extraLegroom_(extraLegroom) {}

void Seat::reserve() {
    if (!available_) {
        throw SeatUnavailableException("Seat " + number_ + " is already reserved");
    }
    available_ = false;
}

void Seat::release() {
    available_ = true;
}

bool Seat::isWindow() const {
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(letter_)));
    return upper == 'A' || upper == 'F';
}

double Seat::priceMultiplier() const {
    const std::string cabin = lowerCopy(travelClass_);
    double multiplier = 1.0;
    if (cabin == "first") {
        multiplier = kFirstClassMultiplier;
    } else if (cabin == "business") {
        multiplier = kBusinessClassMultiplier;
    } else if (cabin == "comfort" || cabin == "premium economy") {
        multiplier = kComfortClassMultiplier;
    }
    if (extraLegroom_) {
        multiplier += kExtraLegroomSurcharge;
    }
    return multiplier;
}

} // namespace airline
