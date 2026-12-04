/**
 * @file Fleet.cpp
 * @brief Aircraft types, fuel, engines, aircraft families and hangars.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

namespace airline {
namespace {
constexpr int kWideBodySeatThreshold = 250;
constexpr double kLowFuelFraction = 0.2;
constexpr double kPercentScale = 100.0;
constexpr int kEngineOverhaulHours = 20000;
} // namespace

// ---------------------------------------------------------------------
// AircraftType
// ---------------------------------------------------------------------

AircraftType::AircraftType()
    : seatCapacity_(0), maxRange_(0.0), fuelBurnPerKm_(0.0) {}

AircraftType::AircraftType(std::string manufacturer, std::string model,
                           int seatCapacity, double maxRange, double fuelBurnPerKm)
    : manufacturer_(std::move(manufacturer)), model_(std::move(model)),
      seatCapacity_(seatCapacity), maxRange_(maxRange), fuelBurnPerKm_(fuelBurnPerKm) {}

bool AircraftType::canReach(double distance) const {
    return distance >= 0.0 && distance <= maxRange_;
}

double AircraftType::estimateFuel(double distance) const {
    return distance > 0.0 ? distance * fuelBurnPerKm_ : 0.0;
}

bool AircraftType::isWideBody() const {
    return seatCapacity_ > kWideBodySeatThreshold;
}

bool AircraftType::validate() const {
    return !manufacturer_.empty() && !model_.empty() && seatCapacity_ > 0 &&
           maxRange_ > 0.0 && fuelBurnPerKm_ > 0.0;
}

// ---------------------------------------------------------------------
// FuelTank
// ---------------------------------------------------------------------

FuelTank::FuelTank() : capacity_(0.0), level_(0.0) {}

FuelTank::FuelTank(double capacity)
    : capacity_(std::max(0.0, capacity)), level_(std::max(0.0, capacity)) {}

void FuelTank::refuel(double liters) {
    if (liters < 0.0) {
        throw AirlineException("Refuel amount cannot be negative");
    }
    level_ = std::min(capacity_, level_ + liters);
}

double FuelTank::consume(double liters) {
    if (liters < 0.0) {
        throw AirlineException("Fuel consumption cannot be negative");
    }
    const double consumed = std::min(level_, liters);
    level_ -= consumed;
    return consumed;
}

bool FuelTank::isLow() const {
    return capacity_ > 0.0 && level_ < capacity_ * kLowFuelFraction;
}

double FuelTank::percentage() const {
    return capacity_ > 0.0 ? level_ / capacity_ * kPercentScale : 0.0;
}

// ---------------------------------------------------------------------
// Engine
// ---------------------------------------------------------------------

Engine::Engine() : thrust_(0.0), hours_(0), status_("Off") {}

Engine::Engine(std::string serial, double thrust)
    : serial_(std::move(serial)), thrust_(thrust), hours_(0), status_("Off") {}

bool Engine::start() {
    if (status_ == "Running") {
        return false;
    }
    status_ = "Running";
    return true;
}

void Engine::shutdown() {
    status_ = "Off";
}

bool Engine::needsOverhaul() const {
    return hours_ >= kEngineOverhaulHours;
}

void Engine::addHours(int hours) {
    if (hours < 0) {
        throw AirlineException("Engine hours cannot be negative");
    }
    hours_ += hours;
}

// ---------------------------------------------------------------------
// Aircraft
// ---------------------------------------------------------------------

Aircraft::Aircraft()
    : year_(0), status_("Available") {}

Aircraft::Aircraft(std::string registration, AircraftType type, int year, FuelTank tank)
    : registration_(std::move(registration)), type_(std::move(type)), year_(year),
      status_("Available"), fuelTank_(tank) {}

bool Aircraft::isAvailable() const {
    return status_ == "Available";
}

double Aircraft::calculateFuel(double distance) const {
    return type_.estimateFuel(distance);
}

void Aircraft::assignToFlight(Flight& flight) {
    if (!isAvailable()) {
        throw AircraftUnavailableException("Aircraft " + registration_ +
                                           " is not available (status: " + status_ + ")");
    }
    if (flight.getAircraft() != this) {
        throw InvalidFlightException("Flight is linked to another aircraft");
    }
    status_ = "InFlight";
}

void Aircraft::sendToMaintenance() {
    if (status_ == "InFlight") {
        throw AircraftUnavailableException("Cannot send an in-flight aircraft to maintenance");
    }
    status_ = "Maintenance";
}

int Aircraft::age(int currentYear) const {
    return std::max(0, currentYear - year_);
}

double Aircraft::currentRange() const {
    if (type_.getFuelBurnPerKm() <= 0.0) {
        return 0.0;
    }
    return fuelTank_.getLevel() / type_.getFuelBurnPerKm();
}

void Aircraft::addEngine(const Engine& engine) {
    engines_.push_back(engine);
}

double Aircraft::totalThrust() const {
    double total = 0.0;
    for (const Engine& engine : engines_) {
        total += engine.getThrust();
    }
    return total;
}

// ---------------------------------------------------------------------
// Airliner
// ---------------------------------------------------------------------

Airliner::Airliner() = default;

Airliner::Airliner(std::string registration, AircraftType type, int year,
                   FuelTank tank, std::vector<std::string> cabinClasses,
                   std::string ifeSystem)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      cabinClasses_(std::move(cabinClasses)), ifeSystem_(std::move(ifeSystem)) {}

bool Airliner::boardPassengers(int count) {
    if (count < 0) {
        throw InvalidPassengerDataException("Passenger count cannot be negative");
    }
    if (count > totalSeats()) {
        throw SeatUnavailableException("Not enough seats on " + getRegistration());
    }
    return true;
}

int Airliner::totalSeats() const {
    return getType().getSeatCapacity();
}

int Airliner::availableSeats(int booked) const {
    return std::max(0, totalSeats() - booked);
}

bool Airliner::hasWifi() const {
    std::string system = ifeSystem_;
    std::transform(system.begin(), system.end(), system.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return !system.empty() && system != "none";
}

std::string Airliner::category() const {
    return "Airliner";
}

// ---------------------------------------------------------------------
// CargoPlane
// ---------------------------------------------------------------------

CargoPlane::CargoPlane() : cargoCapacity_(0.0), loadedCargo_(0.0) {}

CargoPlane::CargoPlane(std::string registration, AircraftType type, int year,
                       FuelTank tank, double cargoCapacity, std::string loadingSystem)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      cargoCapacity_(cargoCapacity), loadingSystem_(std::move(loadingSystem)),
      loadedCargo_(0.0) {}

bool CargoPlane::loadCargo(double weight) {
    if (weight <= 0.0) {
        throw InvalidCargoException("Cargo weight must be positive");
    }
    if (weight > availableCapacity()) {
        throw CargoCapacityExceededException("Cargo capacity exceeded");
    }
    loadedCargo_ += weight;
    return true;
}

double CargoPlane::unloadCargo(double weight) {
    if (weight <= 0.0 || weight > loadedCargo_) {
        throw InvalidCargoException("Cannot unload the requested weight");
    }
    loadedCargo_ -= weight;
    return loadedCargo_;
}

double CargoPlane::availableCapacity() const {
    return cargoCapacity_ - loadedCargo_;
}

bool CargoPlane::canCarry(double weight) const {
    return weight > 0.0 && weight <= availableCapacity();
}

std::string CargoPlane::category() const {
    return "CargoPlane";
}

// ---------------------------------------------------------------------
// PrivateJet
// ---------------------------------------------------------------------

PrivateJet::PrivateJet() = default;

PrivateJet::PrivateJet(std::string registration, AircraftType type, int year,
                       FuelTank tank, std::string owner, std::string interiorStyle)
    : Aircraft(std::move(registration), std::move(type), year, tank),
      owner_(std::move(owner)), interiorStyle_(std::move(interiorStyle)) {}

bool PrivateJet::isCharter() const {
    return owner_.empty() || owner_ == "Charter";
}

bool PrivateJet::bookCharter(const Passenger& passenger) {
    if (!isAvailable()) {
        throw AircraftUnavailableException("Private jet is not available");
    }
    if (!isCharter()) {
        throw BookingException("Private jet is reserved by its owner, passenger " +
                               passenger.fullName() + " cannot book it");
    }
    status_ = "Chartered";
    return true;
}

std::string PrivateJet::luxuryLevel() const {
    return interiorStyle_ == "Premium" ? "High" : "Standard";
}

std::string PrivateJet::category() const {
    return "PrivateJet";
}

// ---------------------------------------------------------------------
// Hangar
// ---------------------------------------------------------------------

Hangar::Hangar() : number_(0), capacity_(0) {}

Hangar::Hangar(int number, int capacity)
    : number_(number), capacity_(std::max(0, capacity)) {}

bool Hangar::park(Aircraft* aircraft) {
    if (aircraft == nullptr) {
        throw AircraftUnavailableException("Cannot park a null aircraft");
    }
    if (!hasSpace()) {
        throw AircraftUnavailableException("Hangar is full");
    }
    aircraft_.push_back(aircraft);
    return true;
}

bool Hangar::release(const std::string& registration) {
    const auto it = std::find_if(aircraft_.begin(), aircraft_.end(),
                                 [&registration](const Aircraft* aircraft) {
                                     return aircraft->getRegistration() == registration;
                                 });
    if (it == aircraft_.end()) {
        return false;
    }
    aircraft_.erase(it);
    return true;
}

bool Hangar::hasSpace() const {
    return static_cast<int>(aircraft_.size()) < capacity_;
}

double Hangar::occupancy() const {
    if (capacity_ <= 0) {
        return 0.0;
    }
    return static_cast<double>(aircraft_.size()) / capacity_ * kPercentScale;
}

} // namespace airline
