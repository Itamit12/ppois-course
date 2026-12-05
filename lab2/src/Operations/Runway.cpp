/**
 * @file Operations/Runway.cpp
 * @brief Implementation of Runway.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Runway::Runway() : length_(0.0), width_(0.0), available_(true) {}

Runway::Runway(std::string code, double length, double width, std::string surface)
    : code_(std::move(code)), length_(length), width_(width),
      surface_(std::move(surface)), available_(true) {}

bool Runway::canLand(const Aircraft& aircraft) const {
    const double requiredLength = aircraft.getType().isWideBody() ? kWideBodyRunwayLength : kNarrowBodyRunwayLength;
    return length_ >= requiredLength && width_ >= kMinRunwayWidth;
}

bool Runway::occupy() {
    if (!available_) {
        return false;
    }
    available_ = false;
    return true;
}

void Runway::release() {
    available_ = true;
}

bool Runway::isSuitable(const Aircraft& aircraft) const {
    return available_ && canLand(aircraft);
}

} // namespace airline
