/**
 * @file test_airline.cpp
 * @brief Unit tests for the airline domain model.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

using namespace airline;

namespace {

Passenger makePassenger() {
    Passport passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian");
    ContactInfo contact("+7-900-123-45-67", "test@example.com", "+7-900-765-43-21");
    Person person("Test", "Passenger", Date(1, 1, 1990), passport, contact);
    return Passenger(person, 23.0);
}

struct FlightFixture {
    Address from{"A", "Moscow", "Russia", "1", 55.9726, 37.4146};
    Address to{"B", "Saint Petersburg", "Russia", "2", 59.8003, 30.2625};
    Airport origin{"SVO", "Sheremetyevo", "Moscow", from, true};
    Airport destination{"LED", "Pulkovo", "Saint Petersburg", to, true};
    FlightRoute route{&origin, &destination};
    AircraftType type{"Airbus", "A320", 180, 6000.0, 3.5};
    FuelTank tank{24000.0};
    Airliner aircraft{"RA-73701", type, 2019, tank, {"Economy", "Business"}, "Wi-Fi"};
    Flight flight{"SU-100", &route, Date(15, 6, 2026), Date(15, 6, 2026),
                  "09:00", "10:30", &aircraft, 7500.0};
};

} // namespace

TEST(DateTest, ValidationAndArithmetic) {
    EXPECT_TRUE(Date(29, 2, 2024).isValid());
    EXPECT_FALSE(Date(29, 2, 2025).isValid());
    EXPECT_FALSE(Date(31, 4, 2026).isValid());
    EXPECT_EQ(Date(31, 12, 2025).addDays(1).toString(), "01.01.2026");
    EXPECT_EQ(Date(1, 1, 2026).daysBetween(Date(31, 1, 2026)), 30);
    EXPECT_TRUE(Date(1, 1, 2026).isBefore(Date(2, 1, 2026)));
    EXPECT_TRUE(Date(2, 1, 2026).isSameDay(Date(2, 1, 2026)));
}

TEST(DateTest, WeekendDetection) {
    EXPECT_FALSE(Date(1, 1, 2026).isWeekend()); // Thursday
    EXPECT_TRUE(Date(3, 1, 2026).isWeekend());  // Saturday
    EXPECT_TRUE(Date(4, 1, 2026).isWeekend());  // Sunday
}

TEST(MoneyTest, ArithmeticAndFormatting) {
    const Money first(100.0, "RUB");
    const Money second(50.0, "RUB");
    EXPECT_DOUBLE_EQ(first.add(second).getAmount(), 150.0);
    EXPECT_DOUBLE_EQ(first.subtract(second).getAmount(), 50.0);
    EXPECT_DOUBLE_EQ(first.convertTo(0.01, "USD").getAmount(), 1.0);
    EXPECT_TRUE(first.isPositive());
    EXPECT_EQ(first.format(), "100.00 RUB");
}

TEST(PersonTest, AgeAndDocuments) {
    const Date today(15, 6, 2026);
    Passport passport("4510123456", "MVD", Date(1, 1, 2020), Date(1, 1, 2030), "Russian");
    const Person person("Ivan", "Petrov", Date(20, 6, 2000), passport, ContactInfo());
    EXPECT_EQ(person.fullName(), "Ivan Petrov");
    EXPECT_EQ(person.age(today), 25);
    EXPECT_TRUE(person.isAdult(today));
    EXPECT_TRUE(person.hasValidPassport(today));
    EXPECT_FALSE(person.getPassport().isExpired(today));
    EXPECT_EQ(passport.maskedNumber(), "45****56");
}

TEST(ContactTest, EmailValidation) {
    ContactInfo contact("+7-900-123-45-67", "bad-email", "");
    EXPECT_FALSE(contact.isValidEmail());
    EXPECT_TRUE(contact.updateEmail("user@example.com"));
    EXPECT_TRUE(contact.isValidEmail());
    EXPECT_FALSE(contact.updateEmail("broken"));
    EXPECT_EQ(contact.getEmail(), "user@example.com");
}

TEST(AircraftTest, CapacityFuelAndEngines) {
    FlightFixture fixture;
    EXPECT_EQ(fixture.aircraft.totalSeats(), 180);
    EXPECT_EQ(fixture.aircraft.availableSeats(20), 160);
    EXPECT_TRUE(fixture.aircraft.hasWifi());
    EXPECT_DOUBLE_EQ(fixture.aircraft.calculateFuel(100.0), 350.0);
    EXPECT_NEAR(fixture.aircraft.currentRange(), 24000.0 / 3.5, 0.001);
    EXPECT_THROW(fixture.aircraft.boardPassengers(181), SeatUnavailableException);
    fixture.aircraft.addEngine(Engine("E1", 120.0));
    EXPECT_DOUBLE_EQ(fixture.aircraft.totalThrust(), 120.0);
    EXPECT_EQ(fixture.aircraft.category(), "Airliner");
}

TEST(FlightTest, DurationSeatsAndStatus) {
    FlightFixture fixture;
    EXPECT_EQ(fixture.flight.durationMinutes(), 90);
    EXPECT_EQ(fixture.flight.availableSeats(), 180);
    Passenger passenger = makePassenger();
    EXPECT_TRUE(fixture.flight.boardPassenger(passenger));
    EXPECT_EQ(fixture.flight.availableSeats(), 179);
    EXPECT_NEAR(fixture.flight.loadFactor(), 100.0 / 180.0, 0.001);
    fixture.flight.delay(15);
    EXPECT_TRUE(fixture.flight.isDelayed());
    EXPECT_EQ(fixture.flight.getDelayMinutes(), 15);
    fixture.flight.cancel();
    EXPECT_THROW(fixture.flight.boardPassenger(passenger), InvalidFlightException);
}

TEST(TicketTest, CheckInSeatChangeAndRefund) {
    FlightFixture fixture;
    Passenger passenger = makePassenger();
    Seat seat("12A", 12, 'A', "Economy", true);
    Ticket ticket(&passenger, &fixture.flight, &seat, "Economy", Money(1000.0, "RUB"));
    seat.reserve();
    EXPECT_TRUE(ticket.checkIn());

    Terminal terminal("D", 10);
    Gate gate("A12", &terminal);
    terminal.addGate(&gate);
    BoardingPass boardingPass(&ticket, &gate, "08:20");
    EXPECT_TRUE(boardingPass.generate());
    EXPECT_TRUE(boardingPass.validate());
    EXPECT_FALSE(boardingPass.format().empty());
    EXPECT_TRUE(boardingPass.isBoardingNow("08:30"));
    EXPECT_FALSE(boardingPass.isBoardingNow("09:10"));

    Seat another("14C", 14, 'C', "Economy", false);
    EXPECT_TRUE(ticket.changeSeat(&another));
    EXPECT_TRUE(seat.isAvailable());
    EXPECT_FALSE(another.isAvailable());

    const Money refund = ticket.refund();
    EXPECT_DOUBLE_EQ(refund.getAmount(), 900.0);
    EXPECT_FALSE(ticket.isRefundable());
}

TEST(TicketTest, OccupiedSeatThrows) {
    FlightFixture fixture;
    Passenger passenger = makePassenger();
    Seat seat("1A", 1, 'A', "Business", false);
    seat.reserve();
    EXPECT_THROW(seat.reserve(), SeatUnavailableException);
    Ticket ticket(&passenger, &fixture.flight, &seat, "Business", Money(2000.0, "RUB"));
    Seat occupied("2A", 2, 'A', "Business", false);
    occupied.reserve();
    EXPECT_THROW(ticket.changeSeat(&occupied), SeatUnavailableException);
}

TEST(BookingTest, TotalPriceAndSegments) {
    FlightFixture fixture;
    Passenger passenger = makePassenger();
    Seat first("1A", 1, 'A', "Economy", false);
    Seat second("2A", 2, 'A', "Economy", false);
    Ticket ticketA(&passenger, &fixture.flight, &first, "Economy", Money(1000.0, "RUB"));
    Ticket ticketB(&passenger, &fixture.flight, &second, "Economy", Money(500.0, "RUB"));
    Booking booking(&passenger, Date(1, 6, 2026));
    booking.addSegment(&ticketA);
    booking.addSegment(&ticketB);
    EXPECT_EQ(booking.segmentCount(), 2);
    EXPECT_DOUBLE_EQ(booking.totalPrice().getAmount(), 1500.0);
    booking.confirm();
    EXPECT_EQ(booking.getStatus(), "Confirmed");
    booking.cancel();
    EXPECT_EQ(ticketA.getStatus(), "Cancelled");
}

TEST(BaggageTest, OverweightAndFee) {
    Passenger passenger = makePassenger();
    Baggage baggage("BAG-1", 30.0, "80x50x30", &passenger);
    EXPECT_TRUE(baggage.isOverweight(23.0));
    EXPECT_THROW(baggage.checkWeight(23.0), BaggageLimitExceededException);
    EXPECT_DOUBLE_EQ(baggage.calculateFee(23.0, 10.0).getAmount(), 70.0);
    baggage.track("Loaded");
    EXPECT_EQ(baggage.getStatus(), "Loaded");
}

TEST(WeatherTest, SafetyRules) {
    const WeatherReport clear("Clear", 10.0, 9000.0, 20.0, Date(15, 6, 2026));
    EXPECT_TRUE(clear.isSafeForLanding());
    EXPECT_TRUE(clear.isSafeForTakeoff());
    EXPECT_EQ(clear.severity(), 0);

    const WeatherReport storm("Storm", 55.0, 200.0, 5.0, Date(15, 6, 2026));
    EXPECT_FALSE(storm.isSafeForLanding());
    EXPECT_FALSE(storm.isSafeForTakeoff());
    EXPECT_EQ(storm.severity(), 3);
}

TEST(LoyaltyTest, MilesAndTiers) {
    Passenger passenger = makePassenger();
    LoyaltyAccount account(&passenger, Date(1, 1, 2026));
    passenger.linkLoyaltyAccount(&account);
    account.addMiles(25000);
    EXPECT_EQ(account.getTier(), "Silver");
    EXPECT_FALSE(account.isElite());
    account.addMiles(30000);
    EXPECT_EQ(account.getTier(), "Gold");
    EXPECT_TRUE(account.isElite());
    EXPECT_TRUE(account.redeemMiles(1000));
    EXPECT_EQ(account.getMiles(), 54000);
    EXPECT_FALSE(account.redeemMiles(1000000));

    LoyaltyProgram program("SkyMiles", {"Basic", "Silver", "Gold", "Platinum"}, 10.0);
    EXPECT_EQ(program.accrueMiles(100.0), 1000);
    EXPECT_EQ(program.tierFor(120000), "Platinum");
    EXPECT_DOUBLE_EQ(program.calculateDiscount(60000), 10.0);
}

TEST(CrewTest, CompletenessAndDispatch) {
    FlightFixture fixture;
    Passenger passenger = makePassenger();
    Employee pilotBase(passenger, "EMP-1", Date(1, 1, 2015), 200000.0, "Flight Ops");
    Pilot pilot(pilotBase, "PPL-1", 5000, "Captain");
    Employee attendantBase(passenger, "EMP-2", Date(1, 1, 2018), 100000.0, "Cabin");
    FlightAttendant attendant(attendantBase, "Senior");

    Crew crew(2);
    EXPECT_FALSE(crew.isComplete());
    Dispatcher dispatcher(pilotBase, "Day", "DISP-1");
    EXPECT_THROW(dispatcher.assignFlight(fixture.flight, crew), CrewUnavailableException);

    crew.setCaptain(&pilot);
    crew.addMember(&attendant);
    EXPECT_TRUE(crew.isComplete());
    EXPECT_EQ(crew.totalFlightHours(), 5000);
    EXPECT_TRUE(dispatcher.assignFlight(fixture.flight, crew));
    EXPECT_EQ(fixture.flight.getStatus(), "CrewAssigned");
    EXPECT_TRUE(dispatcher.isOnShift("Day"));
}

TEST(PricingTest, SeasonalAndDiscounts) {
    const PricingEngine engine(1.2, 0.9, 500.0);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(7), 1.3);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(1), 0.9);
    EXPECT_DOUBLE_EQ(engine.seasonalMultiplier(3), 1.0);
    EXPECT_DOUBLE_EQ(engine.applyDiscount(Money(1000.0, "RUB"), 10.0).getAmount(), 900.0);
    EXPECT_THROW(engine.applyDiscount(Money(1000.0, "RUB"), 150.0), PaymentException);
}

TEST(MaintenanceTest, OverdueAndCompletion) {
    FlightFixture fixture;
    Passenger passenger = makePassenger();
    Employee mechanicBase(passenger, "EMP-3", Date(1, 1, 2010), 150000.0, "MRO");
    Mechanic mechanic(mechanicBase, "Airframes");
    mechanic.certify("Airbus");
    EXPECT_TRUE(mechanic.canService(fixture.type));

    MaintenanceRecord record(&fixture.aircraft, &mechanic, Date(1, 1, 2026), "A-check",
                             Money(50000.0, "RUB"));
    EXPECT_TRUE(record.isOverdue(Date(15, 6, 2026)));
    record.complete();
    EXPECT_FALSE(record.isOverdue(Date(15, 6, 2026)));
    EXPECT_DOUBLE_EQ(record.calculateCost().getAmount(), 50000.0);
}

TEST(InvoiceTest, TotalsAndPayment) {
    Payment payment(Money(360.0, "RUB"), "Card", Date(15, 6, 2026));
    Invoice invoice("INV-1", &payment, 20.0);
    invoice.addItem(Money(100.0, "RUB"));
    invoice.addItem(Money(200.0, "RUB"));
    EXPECT_DOUBLE_EQ(invoice.subtotal().getAmount(), 300.0);
    EXPECT_DOUBLE_EQ(invoice.total().getAmount(), 360.0);
    EXPECT_FALSE(invoice.isPaid());
    payment.process();
    EXPECT_TRUE(invoice.isPaid());
    EXPECT_THROW(payment.process(), PaymentException);
}

TEST(ExceptionTest, BaseClassCatchesDerivedErrors) {
    EXPECT_THROW(throw InvalidRouteException("bad route"), AirlineException);
    EXPECT_THROW(throw CrewUnavailableException("no crew"), AirlineException);
    EXPECT_THROW(throw BaggageLimitExceededException("heavy"), AirlineException);
}
