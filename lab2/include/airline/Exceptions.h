/**
 * @file Exceptions.h
 * @brief Exception hierarchy for the airline domain model.
 * @author Itamit
 * @date 2026
 */

#ifndef AIRLINE_EXCEPTIONS_H
#define AIRLINE_EXCEPTIONS_H

#include <stdexcept>
#include <string>

namespace airline {

/**
 * @brief Base class for every domain error.
 */
class AirlineException : public std::runtime_error {
public:
    explicit AirlineException(const std::string& message) : std::runtime_error(message) {}
};

class InvalidFlightException : public AirlineException {
public:
    explicit InvalidFlightException(const std::string& message) : AirlineException(message) {}
};

class FlightNotFoundException : public AirlineException {
public:
    explicit FlightNotFoundException(const std::string& message) : AirlineException(message) {}
};

class BookingException : public AirlineException {
public:
    explicit BookingException(const std::string& message) : AirlineException(message) {}
};

class SeatUnavailableException : public AirlineException {
public:
    explicit SeatUnavailableException(const std::string& message) : AirlineException(message) {}
};

class PaymentException : public AirlineException {
public:
    explicit PaymentException(const std::string& message) : AirlineException(message) {}
};

class InsufficientFundsException : public AirlineException {
public:
    explicit InsufficientFundsException(const std::string& message) : AirlineException(message) {}
};

class InvalidPassengerDataException : public AirlineException {
public:
    explicit InvalidPassengerDataException(const std::string& message) : AirlineException(message) {}
};

class BaggageLimitExceededException : public AirlineException {
public:
    explicit BaggageLimitExceededException(const std::string& message) : AirlineException(message) {}
};

class CargoCapacityExceededException : public AirlineException {
public:
    explicit CargoCapacityExceededException(const std::string& message) : AirlineException(message) {}
};

class InvalidCargoException : public AirlineException {
public:
    explicit InvalidCargoException(const std::string& message) : AirlineException(message) {}
};

class AircraftUnavailableException : public AirlineException {
public:
    explicit AircraftUnavailableException(const std::string& message) : AirlineException(message) {}
};

class CrewUnavailableException : public AirlineException {
public:
    explicit CrewUnavailableException(const std::string& message) : AirlineException(message) {}
};

class InvalidLicenseException : public AirlineException {
public:
    explicit InvalidLicenseException(const std::string& message) : AirlineException(message) {}
};

class WeatherRestrictionException : public AirlineException {
public:
    explicit WeatherRestrictionException(const std::string& message) : AirlineException(message) {}
};

class MaintenanceOverdueException : public AirlineException {
public:
    explicit MaintenanceOverdueException(const std::string& message) : AirlineException(message) {}
};

class DuplicateBookingException : public AirlineException {
public:
    explicit DuplicateBookingException(const std::string& message) : AirlineException(message) {}
};

class InvalidRouteException : public AirlineException {
public:
    explicit InvalidRouteException(const std::string& message) : AirlineException(message) {}
};

} // namespace airline

#endif // AIRLINE_EXCEPTIONS_H
