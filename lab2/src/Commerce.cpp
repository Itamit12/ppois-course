/**
 * @file Commerce.cpp
 * @brief Seats, tickets, bookings, fares, payments and loyalty.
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
constexpr double kPercentScale = 100.0;
constexpr double kFirstClassMultiplier = 2.5;
constexpr double kBusinessClassMultiplier = 1.8;
constexpr double kComfortClassMultiplier = 1.3;
constexpr double kExtraLegroomSurcharge = 0.1;
constexpr double kDefaultRefundFeePercent = 10.0;
constexpr double kClassUpgradeMultiplier = 1.3;
constexpr int kBoardingWindowMinutes = 30;
constexpr double kDefaultBaggageAllowance = 23.0;
constexpr double kSeasonalFareShare = 0.1;
constexpr long long kMinorUnitsPerUnit = 100;
constexpr double kMilesPerCurrencyUnit = 100.0;
constexpr int kPlatinumMiles = 100000;
constexpr int kGoldMiles = 50000;
constexpr int kSilverMiles = 20000;
constexpr double kPlatinumDiscount = 15.0;
constexpr double kGoldDiscount = 10.0;
constexpr double kSilverDiscount = 5.0;
constexpr double kFuelPriceUnit = 100.0;
constexpr double kFarePriceShare = 0.1;
constexpr int kMinMonth = 1;
constexpr int kMaxMonth = 12;
constexpr int kSummerStartMonth = 6;
constexpr int kSummerEndMonth = 8;
constexpr int kDecemberMonth = 12;
constexpr int kJanuaryMonth = 1;
constexpr double kPeakSummerMultiplier = 1.3;
constexpr double kDecemberMultiplier = 1.2;
constexpr double kJanuaryMultiplier = 0.9;
constexpr double kNeutralMultiplier = 1.0;
constexpr double kDefaultDemandFactor = 1.0;
constexpr double kDefaultFuelPrice = 0.8;
constexpr double kDefaultTaxes = 500.0;
constexpr double kDefaultMilesPerDollar = 10.0;

int parseClock(const std::string& value) {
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

std::string lowerCopy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return value;
}

} // namespace

// ---------------------------------------------------------------------
// Seat
// ---------------------------------------------------------------------

Seat::Seat()
    : row_(0), letter_('A'), travelClass_("Economy"), available_(true),
      extraLegroom_(false) {}

Seat::Seat(std::string number, int row, char letter, std::string travelClass,
           bool extraLegroom)
    : number_(std::move(number)), row_(row), letter_(letter),
      travelClass_(std::move(travelClass)), available_(true),
      extraLegroom_(extraLegroom) {}

void Seat::reserve() {
    if (!available_) {
        throw SeatUnavailableException("Seat " + number_ + " is already reserved");
    }
    available_ = false;
}

void Seat::release() {
    available_ = true;
}

bool Seat::isWindow() const {
    const char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(letter_)));
    return upper == 'A' || upper == 'F';
}

double Seat::priceMultiplier() const {
    const std::string cabin = lowerCopy(travelClass_);
    double multiplier = 1.0;
    if (cabin == "first") {
        multiplier = kFirstClassMultiplier;
    } else if (cabin == "business") {
        multiplier = kBusinessClassMultiplier;
    } else if (cabin == "comfort" || cabin == "premium economy") {
        multiplier = kComfortClassMultiplier;
    }
    if (extraLegroom_) {
        multiplier += kExtraLegroomSurcharge;
    }
    return multiplier;
}

// ---------------------------------------------------------------------
// Ticket
// ---------------------------------------------------------------------

Ticket::Ticket()
    : passenger_(nullptr), flight_(nullptr), seat_(nullptr),
      travelClass_("Economy"), status_("Booked") {}

Ticket::Ticket(Passenger* passenger, Flight* flight, Seat* seat,
               std::string travelClass, Money price)
    : passenger_(passenger), flight_(flight), seat_(seat),
      travelClass_(std::move(travelClass)), price_(std::move(price)),
      status_("Booked") {}

bool Ticket::checkIn() {
    if (status_ == "Cancelled" || status_ == "Used") {
        throw BookingException("Cannot check in a ticket with status " + status_);
    }
    if (flight_ == nullptr) {
        throw BookingException("Ticket has no flight");
    }
    status_ = "CheckedIn";
    return true;
}

void Ticket::cancel() {
    if (status_ == "Used") {
        throw BookingException("A used ticket cannot be cancelled");
    }
    status_ = "Cancelled";
}

Money Ticket::refund() {
    if (!isRefundable()) {
        throw BookingException("Ticket is not refundable");
    }
    status_ = "Refunded";
    return calculateRefund(kDefaultRefundFeePercent);
}

bool Ticket::changeSeat(Seat* newSeat) {
    if (newSeat == nullptr) {
        throw SeatUnavailableException("New seat is null");
    }
    if (!newSeat->isAvailable()) {
        throw SeatUnavailableException("Seat " + newSeat->getNumber() + " is occupied");
    }
    if (seat_ != nullptr) {
        seat_->release();
    }
    newSeat->reserve();
    seat_ = newSeat;
    return true;
}

Money Ticket::calculateRefund(double feePercent) const {
    if (feePercent < 0.0 || feePercent > kPercentScale) {
        throw BookingException("Refund fee must be in range 0..100");
    }
    const double amount = price_.getAmount() * (1.0 - feePercent / kPercentScale);
    return Money(std::max(0.0, amount), price_.getCurrency());
}

bool Ticket::isRefundable() const {
    return status_ != "Used" && status_ != "Cancelled" && status_ != "Refunded";
}

void Ticket::upgradeClass() {
    if (travelClass_ == "Economy") {
        travelClass_ = "Comfort";
    } else if (travelClass_ == "Comfort") {
        travelClass_ = "Business";
    } else {
        travelClass_ = "First";
    }
    price_ = price_.convertTo(kClassUpgradeMultiplier, price_.getCurrency());
}

// ---------------------------------------------------------------------
// Booking
// ---------------------------------------------------------------------

Booking::Booking() : passenger_(nullptr), status_("Draft") {}

Booking::Booking(Passenger* passenger, Date createdAt)
    : passenger_(passenger), status_("Draft"), createdAt_(createdAt) {}

void Booking::addSegment(Ticket* ticket) {
    if (ticket == nullptr) {
        throw BookingException("Cannot add a null ticket to a booking");
    }
    if (std::find(tickets_.begin(), tickets_.end(), ticket) != tickets_.end()) {
        throw DuplicateBookingException("Ticket is already present in the booking");
    }
    tickets_.push_back(ticket);
}

void Booking::confirm() {
    if (tickets_.empty()) {
        throw BookingException("Booking has no segments");
    }
    status_ = "Confirmed";
}

void Booking::cancel() {
    for (Ticket* ticket : tickets_) {
        ticket->cancel();
    }
    status_ = "Cancelled";
}

Money Booking::totalPrice() const {
    if (tickets_.empty()) {
        return Money(0.0, "RUB");
    }
    Money total(0.0, tickets_.front()->getPrice().getCurrency());
    for (const Ticket* ticket : tickets_) {
        total = total.add(ticket->getPrice());
    }
    return total;
}

int Booking::segmentCount() const {
    return static_cast<int>(tickets_.size());
}

// ---------------------------------------------------------------------
// BoardingPass
// ---------------------------------------------------------------------

BoardingPass::BoardingPass()
    : ticket_(nullptr), gate_(nullptr), sequence_(0) {}

BoardingPass::BoardingPass(Ticket* ticket, Gate* gate, std::string boardingTime)
    : ticket_(ticket), gate_(gate), boardingTime_(std::move(boardingTime)),
      sequence_(0) {}

bool BoardingPass::generate() {
    if (ticket_ == nullptr) {
        throw BookingException("Boarding pass has no ticket");
    }
    if (ticket_->getStatus() != "CheckedIn") {
        throw BookingException("Passenger must check in before boarding");
    }
    ++sequence_;
    return true;
}

bool BoardingPass::validate() const {
    return ticket_ != nullptr && gate_ != nullptr && sequence_ > 0;
}

std::string BoardingPass::format() const {
    if (!validate()) {
        return "Invalid boarding pass";
    }
    std::ostringstream out;
    out << "BP-" << sequence_ << " | "
        << ticket_->getPassenger()->fullName() << " | flight "
        << ticket_->getFlight()->getNumber() << " | seat "
        << (ticket_->getSeat() != nullptr ? ticket_->getSeat()->getNumber() : "N/A")
        << " | gate " << gate_->getNumber() << " | boarding " << boardingTime_;
    return out.str();
}

bool BoardingPass::isBoardingNow(const std::string& currentTime) const {
    const int current = parseClock(currentTime);
    const int boarding = parseClock(boardingTime_);
    if (current < 0 || boarding < 0) {
        return false;
    }
    const int difference = current - boarding;
    return difference >= 0 && difference <= kBoardingWindowMinutes;
}

// ---------------------------------------------------------------------
// Fare
// ---------------------------------------------------------------------

Fare::Fare()
    : name_("Standard"), baggageAllowance_(kDefaultBaggageAllowance), refundable_(true) {}

Fare::Fare(std::string name, Money basePrice, double baggageAllowance,
           bool refundable, Money changeFee)
    : name_(std::move(name)), basePrice_(std::move(basePrice)),
      baggageAllowance_(baggageAllowance), refundable_(refundable),
      changeFee_(std::move(changeFee)) {}

Money Fare::calculateFor(const Flight& flight) const {
    const double seasonalPart = flight.getBasePrice() * kSeasonalFareShare;
    return basePrice_.add(Money(seasonalPart, basePrice_.getCurrency()));
}

bool Fare::isRefundable() const {
    return refundable_;
}

Money Fare::changeCost() const {
    return changeFee_;
}

std::string Fare::describe() const {
    std::ostringstream out;
    out << name_ << " fare, baggage " << std::fixed << std::setprecision(0)
        << baggageAllowance_ << " kg, "
        << (refundable_ ? "refundable" : "non-refundable")
        << ", change fee " << changeFee_.format();
    return out.str();
}

// ---------------------------------------------------------------------
// Payment
// ---------------------------------------------------------------------

Payment::Payment() : status_("Pending") {}

Payment::Payment(Money amount, std::string method, Date date)
    : amount_(std::move(amount)), method_(std::move(method)), status_("Pending"),
      date_(date) {}

bool Payment::process() {
    if (!amount_.isPositive()) {
        throw PaymentException("Payment amount must be positive");
    }
    if (status_ == "Completed") {
        throw PaymentException("Payment is already completed");
    }
    status_ = "Completed";
    transactionId_ = "TX-" + std::to_string(static_cast<long long>(amount_.getAmount() * kMinorUnitsPerUnit));
    return true;
}

void Payment::refund() {
    if (status_ != "Completed") {
        throw PaymentException("Only a completed payment can be refunded");
    }
    status_ = "Refunded";
}

bool Payment::isSuccessful() const {
    return status_ == "Completed";
}

void Payment::fail(const std::string& reason) {
    status_ = "Failed";
    reason_ = reason;
}

// ---------------------------------------------------------------------
// Invoice
// ---------------------------------------------------------------------

Invoice::Invoice() : payment_(nullptr), taxRate_(0.0) {}

Invoice::Invoice(std::string number, Payment* payment, double taxRate)
    : number_(std::move(number)), payment_(payment), taxRate_(taxRate) {}

void Invoice::addItem(const Money& item) {
    if (item.getAmount() < 0.0) {
        throw PaymentException("Invoice item cannot be negative");
    }
    items_.push_back(item);
}

Money Invoice::subtotal() const {
    Money total(0.0, "RUB");
    for (const Money& item : items_) {
        total = total.add(item);
    }
    return total;
}

Money Invoice::total() const {
    return subtotal().convertTo(1.0 + taxRate_ / kPercentScale, subtotal().getCurrency());
}

bool Invoice::isPaid() const {
    return payment_ != nullptr && payment_->isSuccessful();
}

// ---------------------------------------------------------------------
// RefundPolicy
// ---------------------------------------------------------------------

RefundPolicy::RefundPolicy() : refundable_(true), feePercent_(kDefaultRefundFeePercent), daysBefore_(1) {}

RefundPolicy::RefundPolicy(bool refundable, double feePercent, int daysBefore)
    : refundable_(refundable), feePercent_(feePercent), daysBefore_(daysBefore) {}

Money RefundPolicy::calculateRefund(const Money& amount) const {
    if (!refundable_) {
        return Money(0.0, amount.getCurrency());
    }
    const double result = amount.getAmount() * (1.0 - feePercent_ / kPercentScale);
    return Money(std::max(0.0, result), amount.getCurrency());
}

bool RefundPolicy::isEligible(const Ticket& ticket) const {
    return refundable_ && ticket.isRefundable();
}

std::string RefundPolicy::describe() const {
    std::ostringstream out;
    out << (refundable_ ? "Refundable" : "Non-refundable")
        << ", fee " << std::fixed << std::setprecision(0) << feePercent_
        << "%, at least " << daysBefore_ << " day(s) before departure";
    return out.str();
}

// ---------------------------------------------------------------------
// PricingEngine
// ---------------------------------------------------------------------

PricingEngine::PricingEngine()
    : demandFactor_(kDefaultDemandFactor), fuelPrice_(kDefaultFuelPrice),
      taxes_(kDefaultTaxes) {}

PricingEngine::PricingEngine(double demandFactor, double fuelPrice, double taxes)
    : demandFactor_(demandFactor), fuelPrice_(fuelPrice), taxes_(taxes) {}

Money PricingEngine::calculateTicketPrice(const Flight& flight, const Fare& fare) const {
    const double price = flight.getBasePrice() * demandFactor_ + fuelPrice_ * kFuelPriceUnit +
                         taxes_ + fare.getBasePrice().getAmount() * kFarePriceShare;
    return Money(price, fare.getBasePrice().getCurrency());
}

Money PricingEngine::applyDiscount(const Money& price, double percent) const {
    if (percent < 0.0 || percent > kPercentScale) {
        throw PaymentException("Discount must be in range 0..100");
    }
    return Money(price.getAmount() * (1.0 - percent / kPercentScale), price.getCurrency());
}

double PricingEngine::seasonalMultiplier(int month) const {
    if (month < kMinMonth || month > kMaxMonth) {
        throw AirlineException("Month must be in range 1..12");
    }
    if (month >= kSummerStartMonth && month <= kSummerEndMonth) {
        return kPeakSummerMultiplier;
    }
    if (month == kDecemberMonth) {
        return kDecemberMultiplier;
    }
    if (month == kJanuaryMonth) {
        return kJanuaryMultiplier;
    }
    return kNeutralMultiplier;
}

// ---------------------------------------------------------------------
// LoyaltyProgram
// ---------------------------------------------------------------------

LoyaltyProgram::LoyaltyProgram()
    : name_("SkyMiles"), tiers_{"Basic", "Silver", "Gold", "Platinum"},
      milesPerDollar_(kDefaultMilesPerDollar) {}

LoyaltyProgram::LoyaltyProgram(std::string name, std::vector<std::string> tiers,
                               double milesPerDollar)
    : name_(std::move(name)), tiers_(std::move(tiers)),
      milesPerDollar_(milesPerDollar) {}

int LoyaltyProgram::accrueMiles(double amount) const {
    if (amount < 0.0) {
        throw AirlineException("Amount cannot be negative");
    }
    return static_cast<int>(amount * milesPerDollar_);
}

Money LoyaltyProgram::redeemMiles(int miles) const {
    if (miles < 0) {
        throw InsufficientFundsException("Miles cannot be negative");
    }
    return Money(miles / kMilesPerCurrencyUnit, "RUB");
}

std::string LoyaltyProgram::tierFor(int miles) const {
    if (miles >= kPlatinumMiles) {
        return "Platinum";
    }
    if (miles >= kGoldMiles) {
        return "Gold";
    }
    if (miles >= kSilverMiles) {
        return "Silver";
    }
    return "Basic";
}

double LoyaltyProgram::calculateDiscount(int miles) const {
    const std::string tier = tierFor(miles);
    if (tier == "Platinum") {
        return kPlatinumDiscount;
    }
    if (tier == "Gold") {
        return kGoldDiscount;
    }
    if (tier == "Silver") {
        return kSilverDiscount;
    }
    return 0.0;
}

// ---------------------------------------------------------------------
// LoyaltyAccount
// ---------------------------------------------------------------------

LoyaltyAccount::LoyaltyAccount() : passenger_(nullptr), miles_(0), tier_("Basic") {}

LoyaltyAccount::LoyaltyAccount(Passenger* passenger, Date joinDate)
    : passenger_(passenger), miles_(0), tier_("Basic"), joinDate_(joinDate) {}

void LoyaltyAccount::addMiles(int miles) {
    if (miles < 0) {
        throw AirlineException("Miles cannot be negative");
    }
    miles_ += miles;
    upgradeTier();
}

bool LoyaltyAccount::redeemMiles(int miles) {
    if (miles < 0) {
        throw InsufficientFundsException("Miles cannot be negative");
    }
    if (miles_ < miles) {
        return false;
    }
    miles_ -= miles;
    return true;
}

void LoyaltyAccount::upgradeTier() {
    if (miles_ >= kPlatinumMiles) {
        tier_ = "Platinum";
    } else if (miles_ >= kGoldMiles) {
        tier_ = "Gold";
    } else if (miles_ >= kSilverMiles) {
        tier_ = "Silver";
    } else {
        tier_ = "Basic";
    }
}

bool LoyaltyAccount::isElite() const {
    return tier_ == "Gold" || tier_ == "Platinum";
}

} // namespace airline
