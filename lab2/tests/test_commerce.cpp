/**
 * @file test_commerce.cpp
 * @brief Unit tests for the commerce module of the airline domain model.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

#include <string>

using namespace airline;

namespace {

Passenger makeCommercePassenger() {
    Passport passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian");
    ContactInfo contact("+7-900-123-45-67", "commerce@example.com", "+7-900-765-43-21");
    Person person("Anna", "Smirnova", Date(1, 1, 1990), passport, contact);
    return Passenger(person, 23.0);
}

struct CommerceFlightFixture {
    Address originAddress{"A", "Moscow", "Russia", "1", 55.9726, 37.4146};
    Address destinationAddress{"B", "Kazan", "Russia", "2", 55.7963, 49.1088};
    Airport origin{"SVO", "Sheremetyevo", "Moscow", originAddress, true};
    Airport destination{"KZN", "Kazan", "Kazan", destinationAddress, true};
    FlightRoute route{&origin, &destination};
    AircraftType type{"Airbus", "A320", 180, 6000.0, 3.5};
    FuelTank tank{24000.0};
    Airliner aircraft{"RA-73701", type, 2019, tank, {"Economy", "Business"}, "Wi-Fi"};
    Flight flight{"SU-200", &route, Date(15, 7, 2026), Date(15, 7, 2026),
                  "09:00", "10:30", &aircraft, 8000.0};
};

Ticket makeCommerceTicket(Passenger* passenger, Flight* flight, Seat* seat,
                          const std::string& travelClass = "Economy",
                          double amount = 1000.0) {
    return Ticket(passenger, flight, seat, travelClass, Money(amount, "RUB"));
}

Seat makeSeat(const std::string& number, int row, char letter,
              const std::string& travelClass = "Economy", bool extraLegroom = false) {
    return Seat(number, row, letter, travelClass, extraLegroom);
}

} // namespace

// ---------------------------------------------------------------------
// Seat
// ---------------------------------------------------------------------

TEST(CommerceSeat, DefaultsAndAccessors) {
    const Seat seat;
    EXPECT_EQ(seat.getNumber(), "");
    EXPECT_EQ(seat.getRow(), 0);
    EXPECT_EQ(seat.getLetter(), 'A');
    EXPECT_EQ(seat.getTravelClass(), "Economy");
    EXPECT_TRUE(seat.isAvailable());
    EXPECT_FALSE(seat.hasExtraLegroom());
    EXPECT_TRUE(seat.isWindow());
}

TEST(CommerceSeat, ReserveReleaseAndWindow) {
    Seat seat = makeSeat("12C", 12, 'c', "Economy", true);
    EXPECT_EQ(seat.getNumber(), "12C");
    EXPECT_EQ(seat.getRow(), 12);
    EXPECT_EQ(seat.getLetter(), 'c');
    EXPECT_EQ(seat.getTravelClass(), "Economy");
    EXPECT_TRUE(seat.hasExtraLegroom());
    EXPECT_FALSE(seat.isWindow());

    seat.reserve();
    EXPECT_FALSE(seat.isAvailable());
    EXPECT_THROW(seat.reserve(), SeatUnavailableException);

    seat.release();
    EXPECT_TRUE(seat.isAvailable());

    const Seat windowSeat = makeSeat("1f", 1, 'F', "Business");
    EXPECT_TRUE(windowSeat.isWindow());
}

TEST(CommerceSeat, PriceMultipliers) {
    EXPECT_DOUBLE_EQ(makeSeat("1A", 1, 'A', "First").priceMultiplier(), 2.5);
    EXPECT_DOUBLE_EQ(makeSeat("2A", 2, 'A', "Business").priceMultiplier(), 1.8);
    EXPECT_DOUBLE_EQ(makeSeat("3A", 3, 'A', "Comfort").priceMultiplier(), 1.3);
    EXPECT_DOUBLE_EQ(makeSeat("4A", 4, 'A', "Premium Economy").priceMultiplier(), 1.3);
    EXPECT_DOUBLE_EQ(makeSeat("5A", 5, 'A', "Economy").priceMultiplier(), 1.0);
    EXPECT_DOUBLE_EQ(makeSeat("6A", 6, 'A', "First", true).priceMultiplier(), 2.6);
    EXPECT_DOUBLE_EQ(makeSeat("7A", 7, 'A', "Economy", true).priceMultiplier(), 1.1);
}

// ---------------------------------------------------------------------
// Ticket
// ---------------------------------------------------------------------

TEST(CommerceTicket, DefaultsAndGetters) {
    Ticket ticket;
    EXPECT_EQ(ticket.getPassenger(), nullptr);
    EXPECT_EQ(ticket.getFlight(), nullptr);
    EXPECT_EQ(ticket.getSeat(), nullptr);
    EXPECT_EQ(ticket.getTravelClass(), "Economy");
    EXPECT_DOUBLE_EQ(ticket.getPrice().getAmount(), 0.0);
    EXPECT_EQ(ticket.getPrice().getCurrency(), "RUB");
    EXPECT_EQ(ticket.getStatus(), "Booked");
    EXPECT_TRUE(ticket.isRefundable());
    EXPECT_THROW(ticket.checkIn(), BookingException);
}

TEST(CommerceTicket, ConstructedGettersAndCheckIn) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("10A", 10, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat);

    EXPECT_EQ(ticket.getPassenger(), &passenger);
    EXPECT_EQ(ticket.getFlight(), &fixture.flight);
    EXPECT_EQ(ticket.getSeat(), &seat);
    EXPECT_EQ(ticket.getTravelClass(), "Economy");
    EXPECT_DOUBLE_EQ(ticket.getPrice().getAmount(), 1000.0);

    EXPECT_TRUE(ticket.checkIn());
    EXPECT_EQ(ticket.getStatus(), "CheckedIn");
    ticket.cancel();
    EXPECT_THROW(ticket.checkIn(), BookingException);
}

TEST(CommerceTicket, CancelAndRefundability) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("11A", 11, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat);

    ticket.cancel();
    EXPECT_EQ(ticket.getStatus(), "Cancelled");
    EXPECT_FALSE(ticket.isRefundable());
    EXPECT_THROW(ticket.refund(), BookingException);
}

TEST(CommerceTicket, RefundAndFeeValidation) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("12A", 12, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat, "Economy", 1000.0);

    EXPECT_DOUBLE_EQ(ticket.calculateRefund(10.0).getAmount(), 900.0);
    EXPECT_DOUBLE_EQ(ticket.calculateRefund(0.0).getAmount(), 1000.0);
    EXPECT_DOUBLE_EQ(ticket.calculateRefund(100.0).getAmount(), 0.0);
    EXPECT_THROW(ticket.calculateRefund(-0.1), BookingException);
    EXPECT_THROW(ticket.calculateRefund(100.1), BookingException);

    const Money refunded = ticket.refund();
    EXPECT_DOUBLE_EQ(refunded.getAmount(), 900.0);
    EXPECT_EQ(refunded.getCurrency(), "RUB");
    EXPECT_EQ(ticket.getStatus(), "Refunded");
    EXPECT_FALSE(ticket.isRefundable());
}

TEST(CommerceTicket, SeatChange) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat original = makeSeat("1A", 1, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &original);

    EXPECT_THROW(ticket.changeSeat(nullptr), SeatUnavailableException);

    Seat occupied = makeSeat("2A", 2, 'A');
    occupied.reserve();
    EXPECT_THROW(ticket.changeSeat(&occupied), SeatUnavailableException);

    Seat replacement = makeSeat("3A", 3, 'A');
    EXPECT_TRUE(ticket.changeSeat(&replacement));
    EXPECT_EQ(ticket.getSeat(), &replacement);
    EXPECT_FALSE(replacement.isAvailable());
    EXPECT_TRUE(original.isAvailable());

    Seat secondReplacement = makeSeat("4A", 4, 'A');
    EXPECT_TRUE(ticket.changeSeat(&secondReplacement));
    EXPECT_TRUE(replacement.isAvailable());
    EXPECT_FALSE(secondReplacement.isAvailable());

    Seat seatForTicketWithoutSeat = makeSeat("5A", 5, 'A');
    Ticket withoutSeat = makeCommerceTicket(&passenger, &fixture.flight, nullptr);
    EXPECT_TRUE(withoutSeat.changeSeat(&seatForTicketWithoutSeat));
    EXPECT_EQ(withoutSeat.getSeat(), &seatForTicketWithoutSeat);
}

TEST(CommerceTicket, UpgradeClass) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("9A", 9, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat, "Economy", 1000.0);

    ticket.upgradeClass();
    EXPECT_EQ(ticket.getTravelClass(), "Comfort");
    EXPECT_DOUBLE_EQ(ticket.getPrice().getAmount(), 1300.0);

    ticket.upgradeClass();
    EXPECT_EQ(ticket.getTravelClass(), "Business");

    ticket.upgradeClass();
    EXPECT_EQ(ticket.getTravelClass(), "First");
}

// ---------------------------------------------------------------------
// Booking
// ---------------------------------------------------------------------

TEST(CommerceBooking, DefaultsAndEmptyTotal) {
    Booking booking;
    EXPECT_EQ(booking.getPassenger(), nullptr);
    EXPECT_EQ(booking.getStatus(), "Draft");
    EXPECT_TRUE(booking.getTickets().empty());
    EXPECT_EQ(booking.segmentCount(), 0);
    EXPECT_DOUBLE_EQ(booking.totalPrice().getAmount(), 0.0);
    EXPECT_EQ(booking.totalPrice().getCurrency(), "RUB");
    EXPECT_THROW(booking.confirm(), BookingException);

    booking.cancel();
    EXPECT_EQ(booking.getStatus(), "Cancelled");
}

TEST(CommerceBooking, SegmentsTotalAndLifecycle) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat firstSeat = makeSeat("1A", 1, 'A');
    Seat secondSeat = makeSeat("2B", 2, 'B');
    Ticket firstTicket = makeCommerceTicket(&passenger, &fixture.flight, &firstSeat,
                                            "Economy", 1000.0);
    Ticket secondTicket = makeCommerceTicket(&passenger, &fixture.flight, &secondSeat,
                                             "Business", 500.0);

    Booking booking(&passenger, Date(1, 7, 2026));
    EXPECT_EQ(booking.getPassenger(), &passenger);
    booking.addSegment(&firstTicket);
    booking.addSegment(&secondTicket);

    EXPECT_EQ(booking.segmentCount(), 2);
    EXPECT_EQ(booking.getTickets().size(), 2u);
    EXPECT_DOUBLE_EQ(booking.totalPrice().getAmount(), 1500.0);

    booking.confirm();
    EXPECT_EQ(booking.getStatus(), "Confirmed");

    booking.cancel();
    EXPECT_EQ(booking.getStatus(), "Cancelled");
    EXPECT_EQ(firstTicket.getStatus(), "Cancelled");
    EXPECT_EQ(secondTicket.getStatus(), "Cancelled");
}

TEST(CommerceBooking, Validation) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("3C", 3, 'C');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat);
    Booking booking(&passenger, Date(2, 7, 2026));

    EXPECT_THROW(booking.addSegment(nullptr), BookingException);
    booking.addSegment(&ticket);
    EXPECT_THROW(booking.addSegment(&ticket), DuplicateBookingException);
}

// ---------------------------------------------------------------------
// BoardingPass
// ---------------------------------------------------------------------

TEST(CommerceBoardingPass, Defaults) {
    BoardingPass boardingPass;
    EXPECT_EQ(boardingPass.getTicket(), nullptr);
    EXPECT_EQ(boardingPass.getGate(), nullptr);
    EXPECT_EQ(boardingPass.getBoardingTime(), "");
    EXPECT_EQ(boardingPass.getSequence(), 0);
    EXPECT_FALSE(boardingPass.validate());
    EXPECT_EQ(boardingPass.format(), "Invalid boarding pass");
    EXPECT_THROW(boardingPass.generate(), BookingException);
}

TEST(CommerceBoardingPass, GenerationValidationAndFormat) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("10A", 10, 'A');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat);

    Terminal terminal("D", 10);
    Gate gate("D12", &terminal);
    terminal.addGate(&gate);

    BoardingPass boardingPass(&ticket, &gate, "08:20");
    EXPECT_EQ(boardingPass.getTicket(), &ticket);
    EXPECT_EQ(boardingPass.getGate(), &gate);
    EXPECT_EQ(boardingPass.getBoardingTime(), "08:20");
    EXPECT_FALSE(boardingPass.validate());
    EXPECT_THROW(boardingPass.generate(), BookingException);

    EXPECT_TRUE(ticket.checkIn());
    EXPECT_TRUE(boardingPass.generate());
    EXPECT_EQ(boardingPass.getSequence(), 1);
    EXPECT_TRUE(boardingPass.validate());

    const std::string formatted = boardingPass.format();
    EXPECT_NE(formatted.find("BP-1"), std::string::npos);
    EXPECT_NE(formatted.find("Anna Smirnova"), std::string::npos);
    EXPECT_NE(formatted.find("SU-200"), std::string::npos);
    EXPECT_NE(formatted.find("10A"), std::string::npos);
    EXPECT_NE(formatted.find("D12"), std::string::npos);
    EXPECT_NE(formatted.find("08:20"), std::string::npos);

    EXPECT_TRUE(boardingPass.generate());
    EXPECT_EQ(boardingPass.getSequence(), 2);
}

TEST(CommerceBoardingPass, BoardingWindow) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat seat = makeSeat("11B", 11, 'B');
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, &seat);
    EXPECT_TRUE(ticket.checkIn());

    Terminal terminal("E", 4);
    Gate gate("E2", &terminal);
    BoardingPass boardingPass(&ticket, &gate, "08:20");
    EXPECT_TRUE(boardingPass.generate());

    EXPECT_TRUE(boardingPass.isBoardingNow("08:20"));
    EXPECT_TRUE(boardingPass.isBoardingNow("08:50"));
    EXPECT_FALSE(boardingPass.isBoardingNow("08:51"));
    EXPECT_FALSE(boardingPass.isBoardingNow("08:19"));
    EXPECT_FALSE(boardingPass.isBoardingNow("0820"));
    EXPECT_FALSE(boardingPass.isBoardingNow("24:00"));
    EXPECT_FALSE(boardingPass.isBoardingNow("08:60"));
}

TEST(CommerceBoardingPass, FormatWithoutSeat) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Ticket ticket = makeCommerceTicket(&passenger, &fixture.flight, nullptr);
    EXPECT_TRUE(ticket.checkIn());

    Terminal terminal("F", 3);
    Gate gate("F1", &terminal);
    BoardingPass boardingPass(&ticket, &gate, "07:00");
    EXPECT_TRUE(boardingPass.generate());
    EXPECT_NE(boardingPass.format().find("N/A"), std::string::npos);
}

// ---------------------------------------------------------------------
// Fare
// ---------------------------------------------------------------------

TEST(CommerceFare, DefaultsAndDescription) {
    const Fare fare;
    EXPECT_EQ(fare.getName(), "Standard");
    EXPECT_DOUBLE_EQ(fare.getBasePrice().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(fare.getBaggageAllowance(), 23.0);
    EXPECT_TRUE(fare.isRefundable());
    EXPECT_DOUBLE_EQ(fare.changeCost().getAmount(), 0.0);
    EXPECT_EQ(fare.describe(), "Standard fare, baggage 23 kg, refundable, change fee 0.00 RUB");
}

TEST(CommerceFare, CalculationAndNonRefundableDescription) {
    CommerceFlightFixture fixture;
    const Fare fare("Flex", Money(5000.0, "RUB"), 30.0, false, Money(750.0, "RUB"));

    EXPECT_EQ(fare.getName(), "Flex");
    EXPECT_DOUBLE_EQ(fare.getBasePrice().getAmount(), 5000.0);
    EXPECT_DOUBLE_EQ(fare.getBaggageAllowance(), 30.0);
    EXPECT_FALSE(fare.isRefundable());
    EXPECT_DOUBLE_EQ(fare.changeCost().getAmount(), 750.0);
    EXPECT_DOUBLE_EQ(fare.calculateFor(fixture.flight).getAmount(), 5800.0);
    EXPECT_EQ(fare.calculateFor(fixture.flight).getCurrency(), "RUB");
    EXPECT_EQ(fare.describe(), "Flex fare, baggage 30 kg, non-refundable, change fee 750.00 RUB");
}

// ---------------------------------------------------------------------
// Payment
// ---------------------------------------------------------------------

TEST(CommercePayment, DefaultsAndFailure) {
    Payment payment;
    EXPECT_DOUBLE_EQ(payment.getAmount().getAmount(), 0.0);
    EXPECT_EQ(payment.getMethod(), "");
    EXPECT_EQ(payment.getStatus(), "Pending");
    EXPECT_EQ(payment.getTransactionId(), "");
    EXPECT_EQ(payment.getReason(), "");
    EXPECT_FALSE(payment.isSuccessful());
    EXPECT_THROW(payment.refund(), PaymentException);

    payment.fail("Card declined");
    EXPECT_EQ(payment.getStatus(), "Failed");
    EXPECT_EQ(payment.getReason(), "Card declined");
    EXPECT_THROW(payment.process(), PaymentException);
}

TEST(CommercePayment, ProcessAndRefund) {
    Payment payment(Money(360.0, "RUB"), "Card", Date(15, 7, 2026));
    EXPECT_EQ(payment.getMethod(), "Card");
    EXPECT_EQ(payment.getDate().getDay(), 15);
    EXPECT_EQ(payment.getDate().getMonth(), 7);
    EXPECT_FALSE(payment.isSuccessful());

    EXPECT_TRUE(payment.process());
    EXPECT_TRUE(payment.isSuccessful());
    EXPECT_EQ(payment.getStatus(), "Completed");
    EXPECT_EQ(payment.getTransactionId(), "TX-36000");
    EXPECT_THROW(payment.process(), PaymentException);

    payment.refund();
    EXPECT_EQ(payment.getStatus(), "Refunded");
    EXPECT_FALSE(payment.isSuccessful());
    EXPECT_THROW(payment.refund(), PaymentException);
}

// ---------------------------------------------------------------------
// Invoice
// ---------------------------------------------------------------------

TEST(CommerceInvoice, DefaultsAndItems) {
    Invoice invoice;
    EXPECT_EQ(invoice.getNumber(), "");
    EXPECT_DOUBLE_EQ(invoice.getTaxRate(), 0.0);
    EXPECT_TRUE(invoice.getItems().empty());
    EXPECT_FALSE(invoice.isPaid());
    EXPECT_DOUBLE_EQ(invoice.subtotal().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(invoice.total().getAmount(), 0.0);

    invoice.addItem(Money(100.0, "RUB"));
    EXPECT_EQ(invoice.getItems().size(), 1u);
    EXPECT_THROW(invoice.addItem(Money(-1.0, "RUB")), PaymentException);
}

TEST(CommerceInvoice, TotalsAndPayment) {
    Payment payment(Money(360.0, "RUB"), "Card", Date(15, 7, 2026));
    Invoice invoice("INV-7", &payment, 20.0);
    EXPECT_EQ(invoice.getNumber(), "INV-7");
    EXPECT_DOUBLE_EQ(invoice.getTaxRate(), 20.0);

    invoice.addItem(Money(100.0, "RUB"));
    invoice.addItem(Money(200.0, "RUB"));
    EXPECT_DOUBLE_EQ(invoice.subtotal().getAmount(), 300.0);
    EXPECT_DOUBLE_EQ(invoice.total().getAmount(), 360.0);
    EXPECT_FALSE(invoice.isPaid());

    payment.process();
    EXPECT_TRUE(invoice.isPaid());
}

// ---------------------------------------------------------------------
// RefundPolicy
// ---------------------------------------------------------------------

TEST(CommerceRefundPolicy, DefaultsAndCalculation) {
    const RefundPolicy policy;
    EXPECT_TRUE(policy.isRefundable());
    EXPECT_DOUBLE_EQ(policy.getFeePercent(), 10.0);
    EXPECT_EQ(policy.getDaysBefore(), 1);
    EXPECT_DOUBLE_EQ(policy.calculateRefund(Money(1000.0, "RUB")).getAmount(), 900.0);
    EXPECT_EQ(policy.describe(), "Refundable, fee 10%, at least 1 day(s) before departure");

    const RefundPolicy nonRefundable(false, 25.0, 3);
    EXPECT_FALSE(nonRefundable.isRefundable());
    EXPECT_DOUBLE_EQ(nonRefundable.getFeePercent(), 25.0);
    EXPECT_EQ(nonRefundable.getDaysBefore(), 3);
    EXPECT_DOUBLE_EQ(nonRefundable.calculateRefund(Money(1000.0, "RUB")).getAmount(), 0.0);
    EXPECT_EQ(nonRefundable.describe(),
              "Non-refundable, fee 25%, at least 3 day(s) before departure");

    const RefundPolicy excessiveFee(true, 120.0, 0);
    EXPECT_DOUBLE_EQ(excessiveFee.calculateRefund(Money(1000.0, "RUB")).getAmount(), 0.0);
}

TEST(CommerceRefundPolicy, Eligibility) {
    CommerceFlightFixture fixture;
    Passenger passenger = makeCommercePassenger();
    Seat activeSeat = makeSeat("20A", 20, 'A');
    Seat cancelledSeat = makeSeat("21A", 21, 'A');
    Ticket activeTicket = makeCommerceTicket(&passenger, &fixture.flight, &activeSeat);
    Ticket cancelledTicket = makeCommerceTicket(&passenger, &fixture.flight, &cancelledSeat);
    cancelledTicket.cancel();

    const RefundPolicy policy(true, 10.0, 2);
    EXPECT_TRUE(policy.isEligible(activeTicket));
    EXPECT_FALSE(policy.isEligible(cancelledTicket));

    const RefundPolicy blocked(false, 10.0, 2);
    EXPECT_FALSE(blocked.isEligible(activeTicket));
}

// ---------------------------------------------------------------------
// PricingEngine
// ---------------------------------------------------------------------

TEST(CommercePricingEngine, DefaultsAndTicketPrice) {
    const PricingEngine engine;
    EXPECT_DOUBLE_EQ(engine.getDemandFactor(), 1.0);
    EXPECT_DOUBLE_EQ(engine.getFuelPrice(), 0.8);
    EXPECT_DOUBLE_EQ(engine.getTaxes(), 500.0);

    CommerceFlightFixture fixture;
    const Fare fare("Flex", Money(5000.0, "RUB"), 30.0, true, Money(0.0, "RUB"));
    const Money price = engine.calculateTicketPrice(fixture.flight, fare);
    EXPECT_DOUBLE_EQ(price.getAmount(), 9080.0);
    EXPECT_EQ(price.getCurrency(), "RUB");
}

TEST(CommercePricingEngine, DiscountsAndSeasonality) {
    const PricingEngine engine(1.2, 0.9, 500.0);
    EXPECT_DOUBLE_EQ(engine.getDemandFactor(), 1.2);
    EXPECT_DOUBLE_EQ(engine.getFuelPrice(), 0.9);
    EXPECT_DOUBLE_EQ(engine.getTaxes(), 500.0);

    EXPECT_DOUBLE_EQ(engine.applyDiscount(Money(1000.0, "RUB"), 25.0).getAmount(), 750.0);
    EXPECT_DOUBLE_EQ(engine.applyDiscount(Money(1000.0, "RUB"), 0.0).getAmount(), 1000.0);
    EXPECT_DOUBLE_EQ(engine.applyDiscount(Money(1000.0, "RUB"), 100.0).getAmount(), 0.0);
    EXPECT_THROW(engine.applyDiscount(Money(1000.0, "RUB"), -1.0), PaymentException);
    EXPECT_THROW(engine.applyDiscount(Money(1000.0, "RUB"), 101.0), PaymentException);

    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(6), 1.3);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(7), 1.3);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(8), 1.3);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(12), 1.2);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(1), 0.9);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(3), 1.0);
    EXPECT_THROW(engine.seasonalMultiplier(0), AirlineException);
    EXPECT_THROW(engine.seasonalMultiplier(13), AirlineException);
}

// ---------------------------------------------------------------------
// LoyaltyProgram
// ---------------------------------------------------------------------

TEST(CommerceLoyaltyProgram, DefaultsAndAccrual) {
    const LoyaltyProgram program;
    EXPECT_EQ(program.getName(), "SkyMiles");
    EXPECT_EQ(program.getTiers().size(), 4u);
    EXPECT_DOUBLE_EQ(program.getMilesPerDollar(), 10.0);

    EXPECT_EQ(program.accrueMiles(150.0), 1500);
    EXPECT_EQ(program.accrueMiles(0.0), 0);
    EXPECT_THROW(program.accrueMiles(-1.0), AirlineException);
}

TEST(CommerceLoyaltyProgram, TiersRedemptionAndDiscounts) {
    const LoyaltyProgram program("SkyMiles", {"Basic", "Silver", "Gold", "Platinum"}, 12.5);
    EXPECT_EQ(program.getName(), "SkyMiles");
    EXPECT_EQ(program.getTiers().size(), 4u);
    EXPECT_DOUBLE_EQ(program.getMilesPerDollar(), 12.5);
    EXPECT_EQ(program.accrueMiles(100.0), 1250);

    EXPECT_EQ(program.tierFor(100000), "Platinum");
    EXPECT_EQ(program.tierFor(99999), "Gold");
    EXPECT_EQ(program.tierFor(50000), "Gold");
    EXPECT_EQ(program.tierFor(49999), "Silver");
    EXPECT_EQ(program.tierFor(20000), "Silver");
    EXPECT_EQ(program.tierFor(19999), "Basic");

    EXPECT_DOUBLE_EQ(program.calculateDiscount(100000), 15.0);
    EXPECT_DOUBLE_EQ(program.calculateDiscount(50000), 10.0);
    EXPECT_DOUBLE_EQ(program.calculateDiscount(20000), 5.0);
    EXPECT_DOUBLE_EQ(program.calculateDiscount(0), 0.0);

    const Money redeemed = program.redeemMiles(500);
    EXPECT_DOUBLE_EQ(redeemed.getAmount(), 5.0);
    EXPECT_EQ(redeemed.getCurrency(), "RUB");
    EXPECT_THROW(program.redeemMiles(-1), InsufficientFundsException);
}

// ---------------------------------------------------------------------
// LoyaltyAccount
// ---------------------------------------------------------------------

TEST(CommerceLoyaltyAccount, Defaults) {
    const LoyaltyAccount account;
    EXPECT_EQ(account.getPassenger(), nullptr);
    EXPECT_EQ(account.getMiles(), 0);
    EXPECT_EQ(account.getTier(), "Basic");
    EXPECT_FALSE(account.isElite());
}

TEST(CommerceLoyaltyAccount, TierUpgrades) {
    Passenger passenger = makeCommercePassenger();
    LoyaltyAccount account(&passenger, Date(1, 1, 2026));
    EXPECT_EQ(account.getPassenger(), &passenger);
    EXPECT_EQ(account.getJoinDate().getYear(), 2026);
    EXPECT_EQ(account.getMiles(), 0);

    account.addMiles(100);
    EXPECT_EQ(account.getTier(), "Basic");
    EXPECT_FALSE(account.isElite());

    account.addMiles(19900);
    EXPECT_EQ(account.getMiles(), 20000);
    EXPECT_EQ(account.getTier(), "Silver");
    EXPECT_FALSE(account.isElite());

    account.addMiles(30000);
    EXPECT_EQ(account.getTier(), "Gold");
    EXPECT_TRUE(account.isElite());

    account.addMiles(50000);
    EXPECT_EQ(account.getMiles(), 100000);
    EXPECT_EQ(account.getTier(), "Platinum");
    EXPECT_TRUE(account.isElite());

    EXPECT_THROW(account.addMiles(-1), AirlineException);
}

TEST(CommerceLoyaltyAccount, Redemption) {
    Passenger passenger = makeCommercePassenger();
    LoyaltyAccount account(&passenger, Date(15, 7, 2026));
    account.addMiles(5000);

    EXPECT_FALSE(account.redeemMiles(6000));
    EXPECT_EQ(account.getMiles(), 5000);
    EXPECT_TRUE(account.redeemMiles(4000));
    EXPECT_EQ(account.getMiles(), 1000);
    EXPECT_THROW(account.redeemMiles(-1), InsufficientFundsException);

    account.upgradeTier();
    EXPECT_EQ(account.getTier(), "Basic");
}
