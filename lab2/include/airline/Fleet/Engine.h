/**
 * @file Fleet/Engine.h
 * @brief Declaration of Engine.
 */

#ifndef AIRLINE_FLEET_ENGINE_H
#define AIRLINE_FLEET_ENGINE_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Jet engine installed on an aircraft. */
class Engine {
public:
    Engine();
    Engine(std::string serial, double thrust);

    bool start();
    void shutdown();
    bool needsOverhaul() const;
    void addHours(int hours);

    std::string getSerial() const { return serial_; }
    double getThrust() const { return thrust_; }
    int getHours() const { return hours_; }
    std::string getStatus() const { return status_; }

private:
    std::string serial_;
    double thrust_;
    int hours_;
    std::string status_;
};

} // namespace airline

#endif // AIRLINE_FLEET_ENGINE_H
