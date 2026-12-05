/**
 * @file Services/CheckInDesk.cpp
 * @brief Implementation of CheckInDesk.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

CheckInDesk::CheckInDesk() : number_(0), terminal_(nullptr), open_(false), queue_(0) {}

CheckInDesk::CheckInDesk(int number, Terminal* terminal)
    : number_(number), terminal_(terminal), open_(false), queue_(0) {}

void CheckInDesk::open() {
    open_ = true;
}

void CheckInDesk::close() {
    open_ = false;
}

bool CheckInDesk::servePassenger() {
    if (!open_) {
        throw BookingException("Check-in desk is closed");
    }
    if (queue_ <= 0) {
        throw BookingException("Check-in queue is empty");
    }
    --queue_;
    return true;
}

int CheckInDesk::queueLength() const {
    return queue_;
}

void CheckInDesk::addToQueue(int count) {
    if (count < 0) {
        throw BookingException("Queue increment cannot be negative");
    }
    queue_ += count;
}

} // namespace airline
