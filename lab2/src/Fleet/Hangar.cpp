/**
 * @file Fleet/Hangar.cpp
 * @brief Implementation of Hangar.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Hangar::Hangar() : number_(0), capacity_(0) {}

Hangar::Hangar(int number, int capacity)
    : number_(number), capacity_(std::max(0, capacity)) {}

bool Hangar::park(Aircraft* aircraft) {
    if (aircraft == nullptr) {
        throw AircraftUnavailableException("Cannot park a null aircraft");
    }
    if (!hasSpace()) {
        throw AircraftUnavailableException("Hangar is full");
    }
    aircraft_.push_back(aircraft);
    return true;
}

bool Hangar::release(const std::string& registration) {
    const auto it = std::find_if(aircraft_.begin(), aircraft_.end(),
                                 [&registration](const Aircraft* aircraft) {
                                     return aircraft->getRegistration() == registration;
                                 });
    if (it == aircraft_.end()) {
        return false;
    }
    aircraft_.erase(it);
    return true;
}

bool Hangar::hasSpace() const {
    return static_cast<int>(aircraft_.size()) < capacity_;
}

double Hangar::occupancy() const {
    if (capacity_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(aircraft_.size()) / capacity_ * kPercentScale;
}

} // namespace airline
