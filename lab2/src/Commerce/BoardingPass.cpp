/**
 * @file Commerce/BoardingPass.cpp
 * @brief Implementation of BoardingPass.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

BoardingPass::BoardingPass()
    : ticket_(nullptr), gate_(nullptr), sequence_(0) {}

BoardingPass::BoardingPass(Ticket* ticket, Gate* gate, std::string boardingTime)
    : ticket_(ticket), gate_(gate), boardingTime_(std::move(boardingTime)),
      sequence_(0) {}

bool BoardingPass::generate() {
    if (ticket_ == nullptr) {
        throw BookingException("Boarding pass has no ticket");
    }
    if (ticket_->getStatus() != "CheckedIn") {
        throw BookingException("Passenger must check in before boarding");
    }
    ++sequence_;
    return true;
}

bool BoardingPass::validate() const {
    return ticket_ != nullptr && gate_ != nullptr && sequence_ > 0;
}

std::string BoardingPass::format() const {
    if (!validate()) {
        return "Invalid boarding pass";
    }
    std::ostringstream out;
    out << "BP-" << sequence_ << " | "
        << ticket_->getPassenger()->fullName() << " | flight "
        << ticket_->getFlight()->getNumber() << " | seat "
        << (ticket_->getSeat() != nullptr ? ticket_->getSeat()->getNumber() : "N/A")
        << " | gate " << gate_->getNumber() << " | boarding " << boardingTime_;
    return out.str();
}

bool BoardingPass::isBoardingNow(const std::string& currentTime) const {
    const int current = parseClock(currentTime);
    const int boarding = parseClock(boardingTime_);
    if (current < 0 || boarding < 0) {
        return false;
    }
    const int difference = current - boarding;
    return difference >= 0 && difference <= kBoardingWindowMinutes;
}

} // namespace airline
