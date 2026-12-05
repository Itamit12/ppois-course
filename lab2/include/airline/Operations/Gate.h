/**
 * @file Operations/Gate.h
 * @brief Declaration of Gate.
 */

#ifndef AIRLINE_OPERATIONS_GATE_H
#define AIRLINE_OPERATIONS_GATE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Boarding gate. */
class Gate {
public:
    Gate();
    Gate(std::string number, Terminal* terminal);

    bool assignFlight(Flight* flight);
    void release();
    bool isOccupied() const;
    bool supportsWideBody() const;

    std::string getNumber() const { return number_; }
    Terminal* getTerminal() const { return terminal_; }
    Flight* getFlight() const { return flight_; }
    bool isAvailable() const { return available_; }

private:
    std::string number_;
    Terminal* terminal_;
    bool available_;
    Flight* flight_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_GATE_H
