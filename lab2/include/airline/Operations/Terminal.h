/**
 * @file Operations/Terminal.h
 * @brief Declaration of Terminal.
 */

#ifndef AIRLINE_OPERATIONS_TERMINAL_H
#define AIRLINE_OPERATIONS_TERMINAL_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Airport terminal with gates. */
class Terminal {
public:
    Terminal();
    Terminal(std::string name, int capacity);

    void addGate(Gate* gate);
    Gate* findFreeGate() const;
    int totalCapacity() const;
    bool isFull() const;

    std::string getName() const { return name_; }
    int getCapacity() const { return capacity_; }
    std::vector<Gate*> getGates() const { return gates_; }

private:
    std::string name_;
    std::vector<Gate*> gates_;
    int capacity_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_TERMINAL_H
