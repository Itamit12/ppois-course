/**
 * @file Operations/Terminal.cpp
 * @brief Implementation of Terminal.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

Terminal::Terminal() : capacity_(0) {}

Terminal::Terminal(std::string name, int capacity)
    : name_(std::move(name)), capacity_(std::max(0, capacity)) {}

void Terminal::addGate(Gate* gate) {
    if (gate == nullptr) {
        throw AirlineException("Cannot add a null gate");
    }
    gates_.push_back(gate);
}

Gate* Terminal::findFreeGate() const {
    const auto it = std::find_if(gates_.begin(), gates_.end(),
                                 [](const Gate* gate) { return gate->isAvailable(); });
    return it == gates_.end() ? nullptr : *it;
}

int Terminal::totalCapacity() const {
    return capacity_ * kPassengersPerGate; // average number of passengers served per gate
}

bool Terminal::isFull() const {
    return findFreeGate() == nullptr;
}

} // namespace airline
