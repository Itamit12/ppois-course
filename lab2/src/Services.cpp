/**
 * @file Services.cpp
 * @brief Baggage, cargo, catering, check-in and customer feedback.
 */

#include "airline/Airline.h"

#include <sstream>

namespace airline {

namespace {
constexpr double kCargoVolumeRate = 10.0;
constexpr double kDangerousCargoSurcharge = 1.5;
constexpr double kPercentScale = 100.0;
constexpr int kPositiveRatingThreshold = 4;
constexpr int kMaxRating = 5;
} // namespace

// ---------------------------------------------------------------------
// Baggage
// ---------------------------------------------------------------------

Baggage::Baggage()
    : weight_(0.0), passenger_(nullptr), status_("Registered") {}

Baggage::Baggage(std::string tag, double weight, std::string dimensions,
                 Passenger* passenger)
    : tag_(std::move(tag)), weight_(weight), dimensions_(std::move(dimensions)),
      passenger_(passenger), status_("Registered") {}

bool Baggage::checkWeight(double limit) const {
    if (limit <= 0.0) {
        throw BaggageLimitExceededException("Baggage limit must be positive");
    }
    if (weight_ > limit) {
        throw BaggageLimitExceededException("Baggage " + tag_ + " exceeds the limit of " +
                                            std::to_string(static_cast<int>(limit)) + " kg");
    }
    return true;
}

bool Baggage::isOverweight(double limit) const {
    return weight_ > limit;
}

Money Baggage::calculateFee(double limit, double ratePerKg) const {
    if (ratePerKg < 0.0) {
        throw BaggageLimitExceededException("Fee rate cannot be negative");
    }
    const double overweight = weight_ - limit;
    return Money(overweight > 0.0 ? overweight * ratePerKg : 0.0, "RUB");
}

void Baggage::track(const std::string& status) {
    if (status.empty()) {
        throw AirlineException("Baggage status cannot be empty");
    }
    status_ = status;
}

// ---------------------------------------------------------------------
// Cargo
// ---------------------------------------------------------------------

Cargo::Cargo()
    : weight_(0.0), volume_(0.0), dangerous_(false) {}

Cargo::Cargo(std::string id, double weight, double volume, std::string type,
             bool dangerous)
    : id_(std::move(id)), weight_(weight), volume_(volume), type_(std::move(type)),
      dangerous_(dangerous) {}

Money Cargo::calculateCost(double ratePerKg) const {
    if (!validate()) {
        throw InvalidCargoException("Cargo data is invalid");
    }
    double price = weight_ * ratePerKg + volume_ * kCargoVolumeRate;
    if (dangerous_) {
        price *= kDangerousCargoSurcharge;
    }
    return Money(price, "RUB");
}

bool Cargo::isDangerous() const {
    return dangerous_;
}

bool Cargo::validate() const {
    return !id_.empty() && weight_ > 0.0 && volume_ > 0.0 && !type_.empty();
}

std::string Cargo::describe() const {
    std::ostringstream out;
    out << "Cargo " << id_ << ": " << weight_ << " kg, " << volume_ << " m3, "
        << type_ << (dangerous_ ? ", dangerous goods" : "");
    return out.str();
}

// ---------------------------------------------------------------------
// Meal
// ---------------------------------------------------------------------

Meal::Meal() : calories_(0), vegetarian_(false) {}

Meal::Meal(std::string type, Money price, int calories, bool vegetarian)
    : type_(std::move(type)), price_(std::move(price)), calories_(calories),
      vegetarian_(vegetarian) {}

bool Meal::isVegetarian() const {
    return vegetarian_;
}

std::string Meal::describe() const {
    std::ostringstream out;
    out << type_ << (vegetarian_ ? " (vegetarian)" : "") << ", " << calories_ << " kcal";
    return out.str();
}

Money Meal::priceWithTax(double taxRate) const {
    if (taxRate < 0.0) {
        throw AirlineException("Tax rate cannot be negative");
    }
    return price_.convertTo(1.0 + taxRate / kPercentScale, price_.getCurrency());
}

// ---------------------------------------------------------------------
// CateringOrder
// ---------------------------------------------------------------------

CateringOrder::CateringOrder() : flight_(nullptr), delivered_(false) {}

CateringOrder::CateringOrder(Flight* flight) : flight_(flight), delivered_(false) {}

void CateringOrder::addMeal(const Meal& meal) {
    if (delivered_) {
        throw BookingException("Catering order is already delivered");
    }
    meals_.push_back(meal);
}

int CateringOrder::totalCalories() const {
    int total = 0;
    for (const Meal& meal : meals_) {
        total += meal.getCalories();
    }
    return total;
}

void CateringOrder::markDelivered() {
    if (meals_.empty()) {
        throw BookingException("Cannot deliver an empty catering order");
    }
    delivered_ = true;
}

Money CateringOrder::cost() const {
    Money total(0.0, "RUB");
    for (const Meal& meal : meals_) {
        total = total.add(meal.getPrice());
    }
    return total;
}

// ---------------------------------------------------------------------
// CheckInDesk
// ---------------------------------------------------------------------

CheckInDesk::CheckInDesk() : number_(0), terminal_(nullptr), open_(false), queue_(0) {}

CheckInDesk::CheckInDesk(int number, Terminal* terminal)
    : number_(number), terminal_(terminal), open_(false), queue_(0) {}

void CheckInDesk::open() {
    open_ = true;
}

void CheckInDesk::close() {
    open_ = false;
}

bool CheckInDesk::servePassenger() {
    if (!open_) {
        throw BookingException("Check-in desk is closed");
    }
    if (queue_ <= 0) {
        throw BookingException("Check-in queue is empty");
    }
    --queue_;
    return true;
}

int CheckInDesk::queueLength() const {
    return queue_;
}

void CheckInDesk::addToQueue(int count) {
    if (count < 0) {
        throw BookingException("Queue increment cannot be negative");
    }
    queue_ += count;
}

// ---------------------------------------------------------------------
// CustomerFeedback
// ---------------------------------------------------------------------

CustomerFeedback::CustomerFeedback() : passenger_(nullptr), rating_(0) {}

CustomerFeedback::CustomerFeedback(Passenger* passenger, int rating, std::string comment)
    : passenger_(passenger), rating_(rating), comment_(std::move(comment)) {}

bool CustomerFeedback::isPositive() const {
    return rating_ >= kPositiveRatingThreshold;
}

bool CustomerFeedback::escalate() {
    if (rating_ >= kPositiveRatingThreshold) {
        return false;
    }
    comment_ = "[ESCALATED] " + comment_;
    return true;
}

std::string CustomerFeedback::summary() const {
    std::ostringstream out;
    out << "Rating " << rating_ << "/" << kMaxRating << ": " << comment_;
    return out.str();
}

} // namespace airline
