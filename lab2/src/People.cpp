/**
 * @file People.cpp
 * @brief Employees, pilots, cabin crew, mechanics, dispatchers, passengers, crews.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>

namespace airline {

namespace {

constexpr double kPercentScale = 100.0;
constexpr int kMinCabinNumber = 1;
constexpr int kMaxCabinNumber = 4;
constexpr double kDefaultBaggageAllowance = 23.0;
constexpr int kUpgradeMilesCost = 5000;
constexpr int kDefaultCrewSize = 2;
constexpr int kMinimumCrewSize = 1;

std::string toLowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

bool containsIgnoreCase(const std::vector<std::string>& values, const std::string& needle) {
    const std::string lowered = toLowerCopy(needle);
    return std::any_of(values.begin(), values.end(), [&lowered](const std::string& value) {
        return toLowerCopy(value) == lowered;
    });
}

} // namespace

// ---------------------------------------------------------------------
// Employee
// ---------------------------------------------------------------------

Employee::Employee() : salary_(0.0), status_("Active") {}

Employee::Employee(const Person& person, std::string employeeId, Date hireDate,
                   double salary, std::string department)
    : Person(person), employeeId_(std::move(employeeId)), hireDate_(hireDate),
      salary_(salary), department_(std::move(department)), status_("Active") {}

void Employee::promote(double raise) {
    if (raise <= 0.0) {
        throw AirlineException("Promotion raise must be positive");
    }
    salary_ += raise;
}

double Employee::calculateBonus(double percent) const {
    return salary_ * percent / kPercentScale;
}

void Employee::terminate() {
    status_ = "Terminated";
}

bool Employee::isActive() const {
    return status_ == "Active";
}

int Employee::yearsOfService(const Date& today) const {
    int result = today.getYear() - hireDate_.getYear();
    if (today.getMonth() < hireDate_.getMonth() ||
        (today.getMonth() == hireDate_.getMonth() && today.getDay() < hireDate_.getDay())) {
        --result;
    }
    return std::max(0, result);
}

// ---------------------------------------------------------------------
// Pilot
// ---------------------------------------------------------------------

Pilot::Pilot() : flightHours_(0), rank_("First Officer") {}

Pilot::Pilot(const Employee& base, std::string licenseNumber, int flightHours,
             std::string rank)
    : Employee(base), licenseNumber_(std::move(licenseNumber)),
      flightHours_(flightHours), rank_(std::move(rank)) {}

void Pilot::addTypeRating(const std::string& typeRating) {
    if (!typeRating.empty()) {
        typeRatings_.push_back(typeRating);
    }
}

bool Pilot::canFly(const AircraftType& type) const {
    if (licenseNumber_.empty()) {
        throw InvalidLicenseException("Pilot has no license number");
    }
    return containsIgnoreCase(typeRatings_, "ALL") ||
           containsIgnoreCase(typeRatings_, type.getModel());
}

void Pilot::addFlightHours(int hours) {
    if (hours < 0) {
        throw InvalidFlightException("Flight hours cannot be negative");
    }
    flightHours_ += hours;
}

void Pilot::upgradeRank() {
    if (rank_ == "First Officer") {
        rank_ = "Captain";
    } else if (rank_ == "Captain") {
        rank_ = "Senior Captain";
    }
}

bool Pilot::isCaptain() const {
    return rank_.find("Captain") != std::string::npos;
}

bool Pilot::renewLicense(const Date& date) {
    if (licenseNumber_.empty() || !date.isValid()) {
        throw InvalidLicenseException("Cannot renew an invalid license");
    }
    return true;
}

// ---------------------------------------------------------------------
// FlightAttendant
// ---------------------------------------------------------------------

FlightAttendant::FlightAttendant() : rank_("Junior") {}

FlightAttendant::FlightAttendant(const Employee& base, std::string rank)
    : Employee(base), rank_(std::move(rank)) {}

void FlightAttendant::addLanguage(const std::string& language) {
    if (language.empty()) {
        throw InvalidPassengerDataException("Language cannot be empty");
    }
    if (!containsIgnoreCase(languages_, language)) {
        languages_.push_back(language);
    }
}

bool FlightAttendant::canSpeak(const std::string& language) const {
    return containsIgnoreCase(languages_, language);
}

bool FlightAttendant::assignToCabin(int cabinNumber) {
    if (cabinNumber < kMinCabinNumber || cabinNumber > kMaxCabinNumber) {
        throw InvalidFlightException("Cabin number must be in range 1..4");
    }
    certifications_.push_back("Cabin-" + std::to_string(cabinNumber));
    return true;
}

bool FlightAttendant::isSenior() const {
    return rank_ == "Senior" || rank_ == "Purser";
}

// ---------------------------------------------------------------------
// Mechanic
// ---------------------------------------------------------------------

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

// ---------------------------------------------------------------------
// Dispatcher
// ---------------------------------------------------------------------

Dispatcher::Dispatcher() : shift_("Day") {}

Dispatcher::Dispatcher(const Employee& base, std::string shift,
                       std::string radioCallsign)
    : Employee(base), shift_(std::move(shift)), radioCallsign_(std::move(radioCallsign)) {}

bool Dispatcher::assignFlight(Flight& flight, Crew& crew) {
    if (!crew.isComplete()) {
        throw CrewUnavailableException("Crew is not complete for flight " + flight.getNumber());
    }
    if (flight.getStatus() == "Cancelled") {
        throw InvalidFlightException("Cannot assign crew to a cancelled flight");
    }
    flight.setStatus("CrewAssigned");
    return true;
}

void Dispatcher::releaseFlight(Flight& flight) {
    if (flight.getStatus() == "Cancelled") {
        throw InvalidFlightException("Cancelled flight cannot be released");
    }
    flight.setStatus("Scheduled");
}

void Dispatcher::handleEmergency(const IncidentReport& report) {
    if (report.isCritical()) {
        radioCallsign_ = "EMERGENCY";
    }
}

bool Dispatcher::isOnShift(const std::string& shift) const {
    return shift_ == shift;
}

// ---------------------------------------------------------------------
// Passenger
// ---------------------------------------------------------------------

Passenger::Passenger() : loyaltyAccount_(nullptr), baggageAllowance_(kDefaultBaggageAllowance) {}

Passenger::Passenger(const Person& person, double baggageAllowance)
    : Person(person), loyaltyAccount_(nullptr), baggageAllowance_(baggageAllowance) {}

void Passenger::addMiles(int miles) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    loyaltyAccount_->addMiles(miles);
}

bool Passenger::redeemMiles(int miles) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    return loyaltyAccount_->redeemMiles(miles);
}

bool Passenger::upgradeClass(Ticket& ticket) {
    if (loyaltyAccount_ == nullptr) {
        throw BookingException("Passenger has no loyalty account");
    }
    if (!loyaltyAccount_->redeemMiles(kUpgradeMilesCost)) {
        throw InsufficientFundsException("Not enough miles for an upgrade");
    }
    ticket.upgradeClass();
    return true;
}

bool Passenger::hasValidDocuments(const Date& date) const {
    return hasValidPassport(date);
}

void Passenger::requestSpecialAssistance(const std::string& note) {
    preferences_ = note;
}

void Passenger::linkLoyaltyAccount(LoyaltyAccount* account) {
    loyaltyAccount_ = account;
}

// ---------------------------------------------------------------------
// Crew
// ---------------------------------------------------------------------

Crew::Crew() : captain_(nullptr), minSize_(kDefaultCrewSize) {}

Crew::Crew(int minSize) : captain_(nullptr), minSize_(std::max(kMinimumCrewSize, minSize)) {}

void Crew::addMember(Employee* member) {
    if (member == nullptr) {
        throw CrewUnavailableException("Cannot add a null crew member");
    }
    const bool alreadyPresent =
        std::any_of(members_.begin(), members_.end(), [member](const Employee* existing) {
            return existing->getEmployeeId() == member->getEmployeeId();
        });
    if (!alreadyPresent) {
        members_.push_back(member);
    }
}

bool Crew::removeMember(const std::string& employeeId) {
    const auto it = std::find_if(members_.begin(), members_.end(),
                                 [&employeeId](const Employee* member) {
                                     return member->getEmployeeId() == employeeId;
                                 });
    if (it == members_.end()) {
        return false;
    }
    if (captain_ != nullptr && captain_->getEmployeeId() == employeeId) {
        captain_ = nullptr;
    }
    members_.erase(it);
    return true;
}

bool Crew::isComplete() const {
    return captain_ != nullptr && static_cast<int>(members_.size()) >= minSize_;
}

int Crew::totalFlightHours() const {
    int total = 0;
    for (const Employee* member : members_) {
        const auto* pilot = dynamic_cast<const Pilot*>(member);
        if (pilot != nullptr) {
            total += pilot->getFlightHours();
        }
    }
    return total;
}

Employee* Crew::findMember(const std::string& employeeId) const {
    const auto it = std::find_if(members_.begin(), members_.end(),
                                 [&employeeId](const Employee* member) {
                                     return member->getEmployeeId() == employeeId;
                                 });
    return it == members_.end() ? nullptr : *it;
}

void Crew::setCaptain(Pilot* captain) {
    if (captain == nullptr) {
        throw CrewUnavailableException("Captain cannot be null");
    }
    captain_ = captain;
    addMember(captain);
}

// ---------------------------------------------------------------------
// CrewAssignment
// ---------------------------------------------------------------------

CrewAssignment::CrewAssignment()
    : crew_(nullptr), flight_(nullptr), active_(false) {}

CrewAssignment::CrewAssignment(Crew* crew, Flight* flight, std::string role,
                               Date assignedAt)
    : crew_(crew), flight_(flight), role_(std::move(role)),
      assignedAt_(assignedAt), active_(false) {}

bool CrewAssignment::confirm() {
    if (crew_ == nullptr || flight_ == nullptr) {
        throw CrewUnavailableException("Assignment has no crew or flight");
    }
    if (!crew_->isComplete()) {
        throw CrewUnavailableException("Crew is not complete");
    }
    active_ = true;
    return active_;
}

void CrewAssignment::release() {
    active_ = false;
}

bool CrewAssignment::isActive() const {
    return active_ && flight_ != nullptr && flight_->getStatus() != "Cancelled";
}

} // namespace airline
