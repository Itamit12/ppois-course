/**
 * @file Fleet/Engine.cpp
 * @brief Implementation of Engine.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Engine::Engine() : thrust_(0.0), hours_(0), status_("Off") {}

Engine::Engine(std::string serial, double thrust)
    : serial_(std::move(serial)), thrust_(thrust), hours_(0), status_("Off") {}

bool Engine::start() {
    if (status_ == "Running") {
        return false;
    }
    status_ = "Running";
    return true;
}

void Engine::shutdown() {
    status_ = "Off";
}

bool Engine::needsOverhaul() const {
    return hours_ >= kEngineOverhaulHours;
}

void Engine::addHours(int hours) {
    if (hours < 0) {
        throw AirlineException("Engine hours cannot be negative");
    }
    hours_ += hours;
}

} // namespace airline
