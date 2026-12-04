/**
 * @file Operations.cpp
 * @brief Airports, routes, flights, schedules, runways, gates and weather.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace airline {

namespace {

constexpr int kMaxHour = 23;
constexpr int kMaxMinute = 59;
constexpr int kMinutesPerHour = 60;
constexpr int kMinutesPerDay = 24 * kMinutesPerHour;
constexpr double kPercentScale = 100.0;
constexpr double kDefaultCruiseAltitude = 10000.0;
constexpr double kFuelLitersPerKm = 4.2;
constexpr double kWideBodyRunwayLength = 2500.0;
constexpr double kNarrowBodyRunwayLength = 1500.0;
constexpr double kMinRunwayWidth = 30.0;
constexpr int kPassengersPerGate = 180;
constexpr double kMaxLandingWindSpeed = 40.0;
constexpr double kMinLandingVisibility = 500.0;
constexpr double kMaxTakeoffWindSpeed = 35.0;
constexpr double kMinTakeoffVisibility = 300.0;
constexpr double kSevereWindSpeed = 30.0;
constexpr double kLowVisibility = 1000.0;
constexpr int kMaxSeverityLevel = 3;
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegreesPerHalfTurn = 180.0;
constexpr double kFullTurnDegrees = 360.0;
constexpr int kNavigationUpdateDays = 28;
constexpr double kDefaultVisibility = 10000.0;
constexpr double kDefaultTemperature = 20.0;

int parseTimeToMinutes(const std::string& value) {
    if (value.size() != 5 || value[2] != ':') {
        return -1;
    }
    const int hours = std::stoi(value.substr(0, 2));
    const int minutes = std::stoi(value.substr(3, 2));
    if (hours < 0 || hours > kMaxHour || minutes < 0 || minutes > kMaxMinute) {
        return -1;
    }
    return hours * kMinutesPerHour + minutes;
}

} // namespace

// ---------------------------------------------------------------------
// Airport
// ---------------------------------------------------------------------

Airport::Airport() : international_(false) {}

Airport::Airport(std::string code, std::string name, std::string city,
                 Address address, bool international)
    : code_(std::move(code)), name_(std::move(name)), city_(std::move(city)),
      address_(std::move(address)), international_(international) {}

bool Airport::isInternational() const {
    return international_;
}

double Airport::distanceTo(const Airport& other) const {
    return address_.distanceTo(other.address_);
}

bool Airport::validateCode() const {
    if (code_.size() != 3) {
        return false;
    }
    return std::all_of(code_.begin(), code_.end(), [](unsigned char ch) {
        return std::isupper(ch) != 0;
    });
}

std::string Airport::localName() const {
    return name_ + " (" + city_ + ")";
}

// ---------------------------------------------------------------------
// FlightRoute
// ---------------------------------------------------------------------

FlightRoute::FlightRoute() : origin_(nullptr), destination_(nullptr), distance_(0.0) {}

FlightRoute::FlightRoute(Airport* origin, Airport* destination)
    : origin_(origin), destination_(destination), distance_(0.0) {
    distance_ = calculateDistance();
}

double FlightRoute::calculateDistance() const {
    if (origin_ == nullptr || destination_ == nullptr) {
        return 0.0;
    }
    return origin_->distanceTo(*destination_);
}

double FlightRoute::estimateDuration(double speedKmH) const {
    if (speedKmH <= 0.0) {
        throw InvalidRouteException("Speed must be positive");
    }
    return calculateDistance() / speedKmH;
}

void FlightRoute::addWaypoint(const std::string& waypoint) {
    if (waypoint.empty()) {
        throw InvalidRouteException("Waypoint cannot be empty");
    }
    waypoints_.push_back(waypoint);
    distance_ = calculateDistance();
}

bool FlightRoute::isDirect() const {
    return waypoints_.empty();
}

// ---------------------------------------------------------------------
// Flight
// ---------------------------------------------------------------------

Flight::Flight()
    : route_(nullptr), aircraft_(nullptr), status_("Scheduled"), basePrice_(0.0),
      bookedSeats_(0), delayMinutes_(0) {}

Flight::Flight(std::string number, FlightRoute* route, Date departureDate,
               Date arrivalDate, std::string departureTime, std::string arrivalTime,
               Aircraft* aircraft, double basePrice)
    : number_(std::move(number)), route_(route), departureDate_(departureDate),
      arrivalDate_(arrivalDate), departureTime_(std::move(departureTime)),
      arrivalTime_(std::move(arrivalTime)), aircraft_(aircraft),
      status_("Scheduled"), basePrice_(basePrice), bookedSeats_(0),
      delayMinutes_(0) {}

int Flight::durationMinutes() const {
    const int departure = parseTimeToMinutes(departureTime_);
    const int arrival = parseTimeToMinutes(arrivalTime_);
    if (departure < 0 || arrival < 0) {
        return 0;
    }
    int duration = arrival - departure;
    if (duration < 0) {
        duration += kMinutesPerDay;
    }
    return duration;
}

int Flight::availableSeats() const {
    if (aircraft_ == nullptr) {
        return 0;
    }
    return std::max(0, aircraft_->getType().getSeatCapacity() - bookedSeats_);
}

void Flight::delay(int minutes) {
    if (minutes < 0) {
        throw InvalidFlightException("Delay cannot be negative");
    }
    delayMinutes_ += minutes;
    status_ = "Delayed";
}

void Flight::cancel() {
    if (status_ == "InFlight") {
        throw InvalidFlightException("Cannot cancel an in-flight flight");
    }
    status_ = "Cancelled";
}

bool Flight::boardPassenger(Passenger& passenger) {
    if (passenger.fullName().empty()) {
        throw InvalidPassengerDataException("Passenger has no name");
    }
    if (status_ == "Cancelled") {
        throw InvalidFlightException("Flight " + number_ + " is cancelled");
    }
    if (availableSeats() <= 0) {
        throw SeatUnavailableException("No seats available on flight " + number_);
    }
    ++bookedSeats_;
    return true;
}

double Flight::loadFactor() const {
    if (aircraft_ == nullptr || aircraft_->getType().getSeatCapacity() <= 0) {
        return 0.0;
    }
    return static_cast<double>(bookedSeats_) /
           aircraft_->getType().getSeatCapacity() * kPercentScale;
}

bool Flight::isDelayed() const {
    return status_ == "Delayed" || delayMinutes_ > 0;
}

double Flight::priceWithTax(double taxRate) const {
    if (taxRate < 0.0) {
        throw AirlineException("Tax rate cannot be negative");
    }
    return basePrice_ * (1.0 + taxRate / kPercentScale);
}

void Flight::setStatus(const std::string& status) {
    if (status.empty()) {
        throw InvalidFlightException("Flight status cannot be empty");
    }
    status_ = status;
}

// ---------------------------------------------------------------------
// FlightSchedule
// ---------------------------------------------------------------------

FlightSchedule::FlightSchedule() : season_("Summer") {}

FlightSchedule::FlightSchedule(std::string season) : season_(std::move(season)) {}

void FlightSchedule::addFlight(Flight* flight) {
    if (flight == nullptr) {
        throw InvalidFlightException("Cannot add a null flight");
    }
    const bool duplicate = std::any_of(flights_.begin(), flights_.end(),
                                       [flight](const Flight* existing) {
                                           return existing->getNumber() == flight->getNumber();
                                       });
    if (duplicate) {
        throw InvalidFlightException("Flight " + flight->getNumber() + " already exists");
    }
    flights_.push_back(flight);
}

bool FlightSchedule::removeFlight(const std::string& number) {
    const auto it = std::find_if(flights_.begin(), flights_.end(),
                                 [&number](const Flight* flight) {
                                     return flight->getNumber() == number;
                                 });
    if (it == flights_.end()) {
        return false;
    }
    flights_.erase(it);
    return true;
}

std::vector<Flight*> FlightSchedule::findFlights(const std::string& originCode,
                                                 const std::string& destinationCode) const {
    std::vector<Flight*> result;
    for (Flight* flight : flights_) {
        if (flight->getRoute() == nullptr ||
            flight->getRoute()->getOrigin() == nullptr ||
            flight->getRoute()->getDestination() == nullptr) {
            continue;
        }
        const bool sameRoute =
            flight->getRoute()->getOrigin()->getCode() == originCode &&
            flight->getRoute()->getDestination()->getCode() == destinationCode;
        if (sameRoute && flight->getStatus() != "Cancelled") {
            result.push_back(flight);
        }
    }
    return result;
}

bool FlightSchedule::hasConflict(const Flight& flight) const {
    if (flight.getAircraft() == nullptr) {
        return false;
    }
    return std::any_of(flights_.begin(), flights_.end(), [&flight](const Flight* existing) {
        return existing != &flight && existing->getStatus() != "Cancelled" &&
               existing->getAircraft() == flight.getAircraft() &&
               existing->getDepartureDate().isSameDay(flight.getDepartureDate());
    });
}

std::vector<Flight*> FlightSchedule::flightsOn(const Date& date) const {
    std::vector<Flight*> result;
    for (Flight* flight : flights_) {
        if (flight->getDepartureDate().isSameDay(date)) {
            result.push_back(flight);
        }
    }
    return result;
}

// ---------------------------------------------------------------------
// FlightPlan
// ---------------------------------------------------------------------

FlightPlan::FlightPlan()
    : flight_(nullptr), route_(nullptr), cruiseAltitude_(kDefaultCruiseAltitude),
      fuelRequired_(0.0), approved_(false) {}

FlightPlan::FlightPlan(Flight* flight, FlightRoute* route, double cruiseAltitude)
    : flight_(flight), route_(route), cruiseAltitude_(cruiseAltitude),
      fuelRequired_(0.0), approved_(false) {}

double FlightPlan::calculateFuel() {
    if (route_ == nullptr) {
        throw InvalidRouteException("Flight plan has no route");
    }
    const double distance = route_->calculateDistance();
    fuelRequired_ = distance * kFuelLitersPerKm; // average liters per kilometer
    return fuelRequired_;
}

bool FlightPlan::approve() {
    if (!isValid()) {
        throw InvalidFlightException("Flight plan is incomplete");
    }
    approved_ = true;
    return approved_;
}

void FlightPlan::reject() {
    approved_ = false;
}

bool FlightPlan::isValid() const {
    return flight_ != nullptr && route_ != nullptr && cruiseAltitude_ > 0.0 &&
           fuelRequired_ > 0.0;
}

// ---------------------------------------------------------------------
// Runway
// ---------------------------------------------------------------------

Runway::Runway() : length_(0.0), width_(0.0), available_(true) {}

Runway::Runway(std::string code, double length, double width, std::string surface)
    : code_(std::move(code)), length_(length), width_(width),
      surface_(std::move(surface)), available_(true) {}

bool Runway::canLand(const Aircraft& aircraft) const {
    const double requiredLength = aircraft.getType().isWideBody() ? kWideBodyRunwayLength : kNarrowBodyRunwayLength;
    return length_ >= requiredLength && width_ >= kMinRunwayWidth;
}

bool Runway::occupy() {
    if (!available_) {
        return false;
    }
    available_ = false;
    return true;
}

void Runway::release() {
    available_ = true;
}

bool Runway::isSuitable(const Aircraft& aircraft) const {
    return available_ && canLand(aircraft);
}

// ---------------------------------------------------------------------
// Gate
// ---------------------------------------------------------------------

Gate::Gate() : terminal_(nullptr), available_(true), flight_(nullptr) {}

Gate::Gate(std::string number, Terminal* terminal)
    : number_(std::move(number)), terminal_(terminal), available_(true),
      flight_(nullptr) {}

bool Gate::assignFlight(Flight* flight) {
    if (flight == nullptr) {
        throw InvalidFlightException("Cannot assign a null flight to a gate");
    }
    if (!available_) {
        throw BookingException("Gate " + number_ + " is already occupied");
    }
    available_ = false;
    flight_ = flight;
    return true;
}

void Gate::release() {
    available_ = true;
    flight_ = nullptr;
}

bool Gate::isOccupied() const {
    return !available_;
}

bool Gate::supportsWideBody() const {
    return flight_ != nullptr && flight_->getAircraft() != nullptr &&
           flight_->getAircraft()->getType().isWideBody();
}

// ---------------------------------------------------------------------
// Terminal
// ---------------------------------------------------------------------

Terminal::Terminal() : capacity_(0) {}

Terminal::Terminal(std::string name, int capacity)
    : name_(std::move(name)), capacity_(std::max(0, capacity)) {}

void Terminal::addGate(Gate* gate) {
    if (gate == nullptr) {
        throw AirlineException("Cannot add a null gate");
    }
    gates_.push_back(gate);
}

Gate* Terminal::findFreeGate() const {
    const auto it = std::find_if(gates_.begin(), gates_.end(),
                                 [](const Gate* gate) { return gate->isAvailable(); });
    return it == gates_.end() ? nullptr : *it;
}

int Terminal::totalCapacity() const {
    return capacity_ * kPassengersPerGate; // average number of passengers served per gate
}

bool Terminal::isFull() const {
    return findFreeGate() == nullptr;
}

// ---------------------------------------------------------------------
// WeatherReport
// ---------------------------------------------------------------------

WeatherReport::WeatherReport()
    : condition_("Clear"), windSpeed_(0.0), visibility_(kDefaultVisibility),
      temperature_(kDefaultTemperature) {}

WeatherReport::WeatherReport(std::string condition, double windSpeed,
                             double visibility, double temperature, Date timestamp)
    : condition_(std::move(condition)), windSpeed_(windSpeed), visibility_(visibility),
      temperature_(temperature), timestamp_(timestamp) {}

bool WeatherReport::isSafeForLanding() const {
    return windSpeed_ < kMaxLandingWindSpeed && visibility_ >= kMinLandingVisibility && condition_ != "Storm";
}

bool WeatherReport::isSafeForTakeoff() const {
    return windSpeed_ < kMaxTakeoffWindSpeed && visibility_ >= kMinTakeoffVisibility && condition_ != "Storm";
}

int WeatherReport::severity() const {
    int level = 0;
    if (windSpeed_ > kSevereWindSpeed) {
        ++level;
    }
    if (visibility_ < kLowVisibility) {
        ++level;
    }
    if (condition_ == "Storm") {
        ++level;
    }
    return std::min(level, kMaxSeverityLevel);
}

std::string WeatherReport::describe() const {
    std::ostringstream out;
    out << condition_ << ", wind " << std::fixed << std::setprecision(1)
        << windSpeed_ << " km/h, visibility " << std::setprecision(0)
        << visibility_ << " m, " << temperature_ << " C";
    return out.str();
}

// ---------------------------------------------------------------------
// NavigationSystem
// ---------------------------------------------------------------------

NavigationSystem::NavigationSystem() : version_("1.0"), waypointCount_(0) {}

NavigationSystem::NavigationSystem(std::string version, Date lastUpdate)
    : version_(std::move(version)), lastUpdate_(lastUpdate), waypointCount_(0) {}

void NavigationSystem::addWaypoint(int count) {
    if (count <= 0) {
        throw AirlineException("Waypoint count must be positive");
    }
    waypointCount_ += count;
}

double NavigationSystem::calculateBearing(double lat1, double lon1,
                                          double lat2, double lon2) const {
    const double pi = kPi;
    const double phi1 = lat1 * pi / kDegreesPerHalfTurn;
    const double phi2 = lat2 * pi / kDegreesPerHalfTurn;
    const double dLambda = (lon2 - lon1) * pi / kDegreesPerHalfTurn;
    const double y = std::sin(dLambda) * std::cos(phi2);
    const double x = std::cos(phi1) * std::sin(phi2) -
                     std::sin(phi1) * std::cos(phi2) * std::cos(dLambda);
    double bearing = std::atan2(y, x) * kDegreesPerHalfTurn / pi;
    if (bearing < 0.0) {
        bearing += kFullTurnDegrees;
    }
    return bearing;
}

bool NavigationSystem::isOutdated(const Date& today) const {
    return lastUpdate_.daysBetween(today) > kNavigationUpdateDays;
}

} // namespace airline
