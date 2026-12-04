/**
 * @file Management.cpp
 * @brief Departments, hubs, maintenance, logs, incidents, reports and the airline root.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <sstream>

namespace airline {
namespace {
constexpr double kPrimaryHubShare = 0.5;
constexpr double kPercentScale = 100.0;
constexpr int kMaintenanceOverdueDays = 30;
constexpr int kMaxIncidentSeverity = 5;
constexpr int kCriticalIncidentSeverity = 4;
constexpr std::size_t kMinEmergencySteps = 3;
constexpr double kMaxShare = 1.0;
} // namespace

// ---------------------------------------------------------------------
// Department
// ---------------------------------------------------------------------

Department::Department() : budget_(0.0) {}

Department::Department(std::string name, double budget)
    : name_(std::move(name)), budget_(budget) {}

void Department::addEmployee(Employee* employee) {
    if (employee == nullptr) {
        throw AirlineException("Cannot add a null employee to a department");
    }
    employees_.push_back(employee);
}

double Department::totalSalary() const {
    double total = 0.0;
    for (const Employee* employee : employees_) {
        total += employee->getSalary();
    }
    return total;
}

bool Department::isOverBudget() const {
    return totalSalary() > budget_;
}

Employee* Department::findEmployee(const std::string& id) const {
    const auto it = std::find_if(employees_.begin(), employees_.end(),
                                 [&id](const Employee* employee) {
                                     return employee->getEmployeeId() == id;
                                 });
    return it == employees_.end() ? nullptr : *it;
}

// ---------------------------------------------------------------------
// Hub
// ---------------------------------------------------------------------

Hub::Hub() : airport_(nullptr), share_(0.0), dailyFlights_(0) {}

Hub::Hub(Airport* airport, double share, int dailyFlights)
    : airport_(airport), share_(share), dailyFlights_(dailyFlights) {}

void Hub::increaseShare(double delta) {
    if (delta < 0.0) {
        throw AirlineException("Hub share delta cannot be negative");
    }
    share_ = std::min(kMaxShare, share_ + delta);
}

bool Hub::isPrimary() const {
    return share_ >= kPrimaryHubShare;
}

std::string Hub::describe() const {
    std::ostringstream out;
    out << (airport_ != nullptr ? airport_->getCode() : "N/A") << ": "
        << static_cast<int>(share_ * kPercentScale) << "% of traffic, "
        << dailyFlights_ << " daily flights";
    return out.str();
}

// ---------------------------------------------------------------------
// MaintenanceRecord
// ---------------------------------------------------------------------

MaintenanceRecord::MaintenanceRecord()
    : aircraft_(nullptr), mechanic_(nullptr), completed_(false) {}

MaintenanceRecord::MaintenanceRecord(Aircraft* aircraft, Mechanic* mechanic,
                                     Date date, std::string type, Money cost)
    : aircraft_(aircraft), mechanic_(mechanic), date_(date), type_(std::move(type)),
      cost_(std::move(cost)), completed_(false) {}

void MaintenanceRecord::complete() {
    if (aircraft_ == nullptr) {
        throw MaintenanceOverdueException("Maintenance record has no aircraft");
    }
    completed_ = true;
}

Money MaintenanceRecord::calculateCost() const {
    return cost_;
}

bool MaintenanceRecord::isOverdue(const Date& today) const {
    return !completed_ && date_.daysBetween(today) > kMaintenanceOverdueDays;
}

std::string MaintenanceRecord::describe() const {
    std::ostringstream out;
    out << type_ << " for "
        << (aircraft_ != nullptr ? aircraft_->getRegistration() : "N/A")
        << " by " << (mechanic_ != nullptr ? mechanic_->fullName() : "N/A")
        << ", cost " << cost_.format() << ", "
        << (completed_ ? "completed" : "planned");
    return out.str();
}

// ---------------------------------------------------------------------
// MaintenanceSchedule
// ---------------------------------------------------------------------

MaintenanceSchedule::MaintenanceSchedule()
    : aircraft_(nullptr), intervalDays_(0) {}

MaintenanceSchedule::MaintenanceSchedule(Aircraft* aircraft, int intervalDays,
                                         Date lastCheck)
    : aircraft_(aircraft), intervalDays_(intervalDays), lastCheck_(lastCheck) {}

Date MaintenanceSchedule::scheduleNext() const {
    if (aircraft_ == nullptr) {
        throw MaintenanceOverdueException("Schedule has no aircraft");
    }
    if (intervalDays_ <= 0) {
        throw MaintenanceOverdueException("Maintenance interval must be positive");
    }
    return lastCheck_.addDays(intervalDays_);
}

bool MaintenanceSchedule::isDue(const Date& today) const {
    return !today.isBefore(scheduleNext());
}

void MaintenanceSchedule::postpone(int days) {
    if (days < 0) {
        throw AirlineException("Postpone days cannot be negative");
    }
    lastCheck_ = lastCheck_.addDays(days);
}

// ---------------------------------------------------------------------
// FlightLog
// ---------------------------------------------------------------------

FlightLog::FlightLog() : flight_(nullptr), closed_(false) {}

FlightLog::FlightLog(Flight* flight) : flight_(flight), closed_(false) {}

void FlightLog::addEntry(const std::string& entry) {
    if (closed_) {
        throw InvalidFlightException("Flight log is closed");
    }
    if (entry.empty()) {
        throw InvalidFlightException("Log entry cannot be empty");
    }
    entries_.push_back(entry);
}

void FlightLog::close() {
    if (flight_ == nullptr) {
        throw InvalidFlightException("Log has no flight");
    }
    closed_ = true;
}

int FlightLog::duration() const {
    return flight_ != nullptr ? flight_->durationMinutes() : 0;
}

std::string FlightLog::summary() const {
    std::ostringstream out;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        if (i > 0) {
            out << "; ";
        }
        out << entries_[i];
    }
    return out.str();
}

// ---------------------------------------------------------------------
// IncidentReport
// ---------------------------------------------------------------------

IncidentReport::IncidentReport()
    : flight_(nullptr), severity_(0), resolved_(false) {}

IncidentReport::IncidentReport(Flight* flight, int severity, std::string description)
    : flight_(flight), severity_(severity), description_(std::move(description)),
      resolved_(false) {}

void IncidentReport::escalate() {
    if (resolved_) {
        throw AirlineException("Cannot escalate a resolved incident");
    }
    severity_ = std::min(kMaxIncidentSeverity, severity_ + 1);
}

void IncidentReport::resolve() {
    resolved_ = true;
}

bool IncidentReport::isCritical() const {
    return severity_ >= kCriticalIncidentSeverity;
}

// ---------------------------------------------------------------------
// EmergencyProcedure
// ---------------------------------------------------------------------

EmergencyProcedure::EmergencyProcedure() : durationMinutes_(0) {}

EmergencyProcedure::EmergencyProcedure(std::string type, int durationMinutes)
    : type_(std::move(type)), durationMinutes_(durationMinutes) {}

void EmergencyProcedure::addStep(const std::string& step) {
    if (step.empty()) {
        throw AirlineException("Emergency step cannot be empty");
    }
    steps_.push_back(step);
}

std::string EmergencyProcedure::execute() const {
    if (steps_.empty()) {
        throw AirlineException("Emergency procedure has no steps");
    }
    std::ostringstream out;
    for (std::size_t i = 0; i < steps_.size(); ++i) {
        if (i > 0) {
            out << " -> ";
        }
        out << steps_[i];
    }
    return out.str();
}

bool EmergencyProcedure::isComplete() const {
    return steps_.size() >= kMinEmergencySteps;
}

// ---------------------------------------------------------------------
// RevenueReport
// ---------------------------------------------------------------------

RevenueReport::RevenueReport() : period_("Current") {}

RevenueReport::RevenueReport(std::string period) : period_(std::move(period)) {}

Money RevenueReport::profit() const {
    return revenue_.subtract(expenses_);
}

double RevenueReport::margin() const {
    if (revenue_.getAmount() <= 0.0) {
        return 0.0;
    }
    return profit().getAmount() / revenue_.getAmount() * kPercentScale;
}

void RevenueReport::addRevenue(const Money& amount) {
    if (amount.getAmount() < 0.0) {
        throw PaymentException("Revenue cannot be negative");
    }
    revenue_ = revenue_.add(amount);
}

void RevenueReport::addExpense(const Money& amount) {
    if (amount.getAmount() < 0.0) {
        throw PaymentException("Expense cannot be negative");
    }
    expenses_ = expenses_.add(amount);
}

// ---------------------------------------------------------------------
// CrewRoster
// ---------------------------------------------------------------------

CrewRoster::CrewRoster() = default;

CrewRoster::CrewRoster(std::string month) : month_(std::move(month)) {}

void CrewRoster::assign(CrewAssignment* assignment) {
    if (assignment == nullptr) {
        throw CrewUnavailableException("Cannot assign a null crew assignment");
    }
    assignments_.push_back(assignment);
}

bool CrewRoster::unassign(const std::string& flightNumber) {
    const auto it = std::find_if(assignments_.begin(), assignments_.end(),
                                 [&flightNumber](const CrewAssignment* assignment) {
                                     return assignment->getFlight() != nullptr &&
                                            assignment->getFlight()->getNumber() == flightNumber;
                                 });
    if (it == assignments_.end()) {
        return false;
    }
    (*it)->release();
    assignments_.erase(it);
    return true;
}

Crew* CrewRoster::crewForFlight(const std::string& flightNumber) const {
    const auto it = std::find_if(assignments_.begin(), assignments_.end(),
                                 [&flightNumber](const CrewAssignment* assignment) {
                                     return assignment->getFlight() != nullptr &&
                                            assignment->getFlight()->getNumber() == flightNumber;
                                 });
    if (it == assignments_.end()) {
        throw FlightNotFoundException("No crew assignment for flight " + flightNumber);
    }
    return (*it)->getCrew();
}

bool CrewRoster::isCovered(const std::string& flightNumber) const {
    return std::any_of(assignments_.begin(), assignments_.end(),
                       [&flightNumber](const CrewAssignment* assignment) {
                           return assignment->getFlight() != nullptr &&
                                  assignment->getFlight()->getNumber() == flightNumber &&
                                  assignment->isActive();
                       });
}

// ---------------------------------------------------------------------
// AirlineCompany
// ---------------------------------------------------------------------

AirlineCompany::AirlineCompany() : name_("Airline") {}

AirlineCompany::AirlineCompany(std::string name) : name_(std::move(name)) {}

void AirlineCompany::hire(Employee* employee) {
    if (employee == nullptr) {
        throw AirlineException("Cannot hire a null employee");
    }
    employees_.push_back(employee);
}

void AirlineCompany::addAircraft(Aircraft* aircraft) {
    if (aircraft == nullptr) {
        throw AircraftUnavailableException("Cannot add a null aircraft");
    }
    fleet_.push_back(aircraft);
}

void AirlineCompany::addRoute(FlightRoute* route) {
    if (route == nullptr) {
        throw InvalidRouteException("Cannot add a null route");
    }
    routes_.push_back(route);
}

void AirlineCompany::addHub(Hub* hub) {
    if (hub == nullptr) {
        throw AirlineException("Cannot add a null hub");
    }
    hubs_.push_back(hub);
}

std::vector<Flight*> AirlineCompany::findFlights(const std::string& originCode,
                                                 const std::string& destinationCode) const {
    return schedule_.findFlights(originCode, destinationCode);
}

Money AirlineCompany::totalRevenue() const {
    return revenue_;
}

Money AirlineCompany::paySalaries() {
    double total = 0.0;
    for (const Employee* employee : employees_) {
        total += employee->getSalary();
    }
    const Money payroll(total, revenue_.getCurrency());
    revenue_ = revenue_.subtract(payroll);
    return payroll;
}

int AirlineCompany::fleetSize() const {
    return static_cast<int>(fleet_.size());
}

} // namespace airline
