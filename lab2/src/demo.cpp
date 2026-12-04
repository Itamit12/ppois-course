/**
 * @file demo.cpp
 * @brief Small end-to-end scenario for the airline domain model.
 */

#include "airline/Airline.h"

#include <iostream>

using namespace airline;

namespace {

/**
 * @brief Holds every object of the demo scenario in dependency order.
 *
 * Members are initialized in declaration order, so each object can safely
 * reference the ones declared above it.
 */
struct DemoScenario {
    Date today{15, 6, 2026};

    Address svoAddress{"Sheremetyevo 1", "Moscow", "Russia", "141400", 55.9726, 37.4146};
    Address ledAddress{"Pulkovskoe shosse 41", "Saint Petersburg", "Russia", "196140",
                       59.8003, 30.2625};
    Airport svo{"SVO", "Sheremetyevo", "Moscow", svoAddress, true};
    Airport led{"LED", "Pulkovo", "Saint Petersburg", ledAddress, true};

    FlightRoute route{&svo, &led};
    AircraftType a320{"Airbus", "A320", 180, 6000.0, 3.5};
    FuelTank tank{24000.0};
    Airliner aircraft{"RA-73701", a320, 2019, tank, {"Economy", "Business"}, "Wi-Fi"};
    Flight flight{"SU-100", &route, today, today, "09:00", "10:30", &aircraft, 7500.0};
    FlightSchedule schedule{"Summer"};

    Passport passport{"4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian"};
    ContactInfo contact{"+7-900-123-45-67", "ivan.petrov@example.com", "+7-900-765-43-21"};
    Person person{"Ivan", "Petrov", Date(20, 6, 2000), passport, contact};
    Passenger passenger{person, 23.0};
    LoyaltyAccount loyalty{&passenger, today};

    Seat seat{"12A", 12, 'A', "Economy", true};
    Ticket ticket{&passenger, &flight, &seat, "Economy", Money(7500.0, "RUB")};
    Booking booking{&passenger, today};
    Payment payment{Money(7500.0, "RUB"), "Card", today};
    Invoice invoice{"INV-2026-001", &payment, 20.0};

    Terminal terminal{"D", 12};
    Gate gate{"A12", &terminal};
    BoardingPass boardingPass{&ticket, &gate, "08:20"};

    Employee pilotBase{person, "EMP-001", Date(1, 3, 2015), 250000.0, "Flight Operations"};
    Pilot pilot{pilotBase, "PPL-778899", 5400, "Captain"};
    Employee attendantBase{person, "EMP-002", Date(1, 5, 2018), 120000.0, "Cabin Crew"};
    FlightAttendant attendant{attendantBase, "Senior"};
    Crew crew{2};
    Dispatcher dispatcher{
        Employee(person, "EMP-003", Date(1, 1, 2016), 180000.0, "Dispatch"), "Day",
        "DISP-7"};

    WeatherReport weather{"Clear", 12.0, 9000.0, 22.0, today};

    /// Sets up the aircraft, schedule and ground infrastructure.
    void prepareOperations() {
        aircraft.addEngine(Engine("ENG-320-1", 120.0));
        aircraft.addEngine(Engine("ENG-320-2", 120.0));
        schedule.addFlight(&flight);
        terminal.addGate(&gate);
        gate.assignFlight(&flight);
    }

    /// Books, pays for and checks in the passenger.
    void preparePassenger() {
        passenger.linkLoyaltyAccount(&loyalty);
        loyalty.addMiles(25000);
        seat.reserve();
        ticket.checkIn();
        booking.addSegment(&ticket);
        booking.confirm();
        payment.process();
        invoice.addItem(ticket.getPrice());
        boardingPass.generate();
    }

    /// Staffs the flight and puts the aircraft into service.
    void prepareCrew() {
        pilot.addTypeRating("A320");
        attendant.addLanguage("English");
        crew.setCaptain(&pilot);
        crew.addMember(&attendant);
        dispatcher.assignFlight(flight, crew);
        aircraft.assignToFlight(flight);
    }

    /// Runs the whole scenario.
    void prepare() {
        prepareOperations();
        preparePassenger();
        prepareCrew();
    }

    /// Prints the resulting state of the scenario.
    void print() const {
        std::cout << "Airline demo\n";
        std::cout << "Flight: " << flight.getNumber() << " " << svo.getCode() << " -> "
                  << led.getCode() << ", duration " << flight.durationMinutes() << " min\n";
        std::cout << "Aircraft: " << aircraft.getRegistration() << " ("
                  << aircraft.category() << "), seats " << aircraft.totalSeats()
                  << ", engines " << aircraft.getEngines().size() << "\n";
        std::cout << "Passenger: " << passenger.fullName() << ", age " << passenger.age(today)
                  << ", tier " << loyalty.getTier() << "\n";
        std::cout << "Seat: " << seat.getNumber() << ", window: "
                  << (seat.isWindow() ? "yes" : "no") << "\n";
        std::cout << "Boarding pass: " << boardingPass.format() << "\n";
        std::cout << "Booking total: " << booking.totalPrice().format()
                  << ", invoice total: " << invoice.total().format() << "\n";
        std::cout << "Crew complete: " << (crew.isComplete() ? "yes" : "no")
                  << ", captain: " << (pilot.isCaptain() ? "yes" : "no")
                  << ", flight hours: " << crew.totalFlightHours() << "\n";
        std::cout << "Weather: " << weather.describe() << ", safe to land: "
                  << (weather.isSafeForLanding() ? "yes" : "no") << "\n";
        std::cout << "Route distance: " << route.calculateDistance() << " km\n";
    }
};

} // namespace

int main() {
    DemoScenario scenario;
    scenario.prepare();
    scenario.print();
    return 0;
}
