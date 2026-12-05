/**
 * @file Commerce/BoardingPass.h
 * @brief Declaration of BoardingPass.
 */

#ifndef AIRLINE_COMMERCE_BOARDINGPASS_H
#define AIRLINE_COMMERCE_BOARDINGPASS_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Boarding pass issued after check-in. */
class BoardingPass {
public:
    BoardingPass();
    BoardingPass(Ticket* ticket, Gate* gate, std::string boardingTime);

    bool generate();
    bool validate() const;
    std::string format() const;
    bool isBoardingNow(const std::string& currentTime) const;

    Ticket* getTicket() const { return ticket_; }
    Gate* getGate() const { return gate_; }
    std::string getBoardingTime() const { return boardingTime_; }
    int getSequence() const { return sequence_; }

private:
    Ticket* ticket_;
    Gate* gate_;
    std::string boardingTime_;
    int sequence_;
};

} // namespace airline

#endif // AIRLINE_COMMERCE_BOARDINGPASS_H
