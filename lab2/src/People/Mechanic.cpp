/**
 * @file People/Mechanic.cpp
 * @brief Implementation of Mechanic.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

#include "Internal.h"

namespace airline {

Mechanic::Mechanic() = default;

Mechanic::Mechanic(const Employee& base, std::string specialization)
    : Employee(base), specialization_(std::move(specialization)) {}

void Mechanic::certify(const std::string& certificate) {
    if (certificate.empty()) {
        throw InvalidLicenseException("Certificate name cannot be empty");
    }
    certificates_.push_back(certificate);
}

bool Mechanic::canService(const AircraftType& type) const {
    return containsIgnoreCase(certificates_, "ALL") ||
           containsIgnoreCase(certificates_, type.getManufacturer()) ||
           containsIgnoreCase(certificates_, type.getModel());
}

bool Mechanic::inspect(const Aircraft& aircraft) const {
    return aircraft.isAvailable() || aircraft.getStatus() == "Maintenance";
}

} // namespace airline
