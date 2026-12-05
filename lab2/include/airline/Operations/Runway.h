/**
 * @file Operations/Runway.h
 * @brief Declaration of Runway.
 */

#ifndef AIRLINE_OPERATIONS_RUNWAY_H
#define AIRLINE_OPERATIONS_RUNWAY_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

/** @brief Airport runway. */
class Runway {
public:
    Runway();
    Runway(std::string code, double length, double width, std::string surface);

    bool canLand(const Aircraft& aircraft) const;
    bool occupy();
    void release();
    bool isSuitable(const Aircraft& aircraft) const;

    std::string getCode() const { return code_; }
    double getLength() const { return length_; }
    double getWidth() const { return width_; }
    std::string getSurface() const { return surface_; }
    bool isAvailable() const { return available_; }

private:
    std::string code_;
    double length_;
    double width_;
    std::string surface_;
    bool available_;
};

} // namespace airline

#endif // AIRLINE_OPERATIONS_RUNWAY_H
