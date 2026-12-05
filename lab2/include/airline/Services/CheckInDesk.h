/**
 * @file Services/CheckInDesk.h
 * @brief Declaration of CheckInDesk.
 */

#ifndef AIRLINE_SERVICES_CHECKINDESK_H
#define AIRLINE_SERVICES_CHECKINDESK_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Check-in counter at a terminal. */
class CheckInDesk {
public:
    CheckInDesk();
    CheckInDesk(int number, Terminal* terminal);

    void open();
    void close();
    bool servePassenger();
    int queueLength() const;
    void addToQueue(int count);

    int getNumber() const { return number_; }
    Terminal* getTerminal() const { return terminal_; }
    bool isOpen() const { return open_; }
    int getQueue() const { return queue_; }

private:
    int number_;
    Terminal* terminal_;
    bool open_;
    int queue_;
};

} // namespace airline

#endif // AIRLINE_SERVICES_CHECKINDESK_H
