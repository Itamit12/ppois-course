/**
 * @file test_people.cpp
 * @brief Unit tests for the people and crew module (People.cpp).
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

#include <string>
#include <type_traits>

using namespace airline;

namespace {

Person makePerson(const std::string& firstName = "Ivan",
                  const std::string& lastName = "Petrov",
                  const Date& birthDate = Date(1, 1, 1990)) {
    Passport passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian");
    ContactInfo contact("+7-900-123-45-67", "ivan@example.com", "+7-900-765-43-21");
    return Person(firstName, lastName, birthDate, passport, contact);
}

Employee makeEmployee(const std::string& employeeId = "EMP-1",
                      const std::string& department = "Flight Ops",
                      double salary = 100000.0,
                      const Date& hireDate = Date(1, 1, 2015)) {
    return Employee(makePerson(), employeeId, hireDate, salary, department);
}

Passenger makePassenger(double baggageAllowance = 23.0) {
    return Passenger(makePerson(), baggageAllowance);
}

AircraftType makeAircraftType(const std::string& manufacturer = "Airbus",
                              const std::string& model = "A320") {
    return AircraftType(manufacturer, model, 180, 6000.0, 3.5);
}

Flight makeFlight(const std::string& number = "SU-100", Aircraft* aircraft = nullptr) {
    return Flight(number, nullptr, Date(15, 6, 2026), Date(15, 6, 2026),
                  "09:00", "10:30", aircraft, 7500.0);
}

} // namespace

// ---------------------------------------------------------------------
// Employee
// ---------------------------------------------------------------------

TEST(PeopleEmployee, DefaultsAndGetters) {
    Employee employee;
    EXPECT_TRUE(employee.getEmployeeId().empty());
    EXPECT_DOUBLE_EQ(employee.getSalary(), 0.0);
    EXPECT_TRUE(employee.getDepartment().empty());
    EXPECT_EQ(employee.getStatus(), "Active");
    EXPECT_TRUE(employee.isActive());

    Employee hired = makeEmployee("EMP-42", "Cabin", 120000.0, Date(1, 3, 2015));
    EXPECT_EQ(hired.getEmployeeId(), "EMP-42");
    EXPECT_EQ(hired.getDepartment(), "Cabin");
    EXPECT_DOUBLE_EQ(hired.getSalary(), 120000.0);
    EXPECT_EQ(hired.getHireDate().toString(), "01.03.2015");
    EXPECT_EQ(hired.getFirstName(), "Ivan");
    EXPECT_EQ(hired.getLastName(), "Petrov");
    EXPECT_EQ(hired.getBirthDate().toString(), "01.01.1990");
    EXPECT_EQ(hired.getPassport().getNationality(), "Russian");
    EXPECT_EQ(hired.getContact().getEmail(), "ivan@example.com");
    EXPECT_EQ(hired.fullName(), "Ivan Petrov");
}

TEST(PeopleEmployee, InheritsPerson) {
    static_assert(std::is_base_of<Person, Employee>::value,
                  "Employee must derive from Person");
    Employee employee = makeEmployee();
    Person& person = employee;
    EXPECT_EQ(person.fullName(), "Ivan Petrov");
    EXPECT_TRUE(person.hasValidPassport(Date(15, 6, 2026)));
}

TEST(PeopleEmployee, PromotionBonusAndTermination) {
    Employee employee = makeEmployee("EMP-7", "Ops", 100000.0);
    employee.promote(15000.0);
    EXPECT_DOUBLE_EQ(employee.getSalary(), 115000.0);
    EXPECT_DOUBLE_EQ(employee.calculateBonus(10.0), 11500.0);
    EXPECT_THROW(employee.promote(0.0), AirlineException);
    EXPECT_THROW(employee.promote(-500.0), AirlineException);

    employee.terminate();
    EXPECT_EQ(employee.getStatus(), "Terminated");
    EXPECT_FALSE(employee.isActive());
}

TEST(PeopleEmployee, YearsOfService) {
    Employee employee = makeEmployee("EMP-8", "Ops", 100000.0, Date(15, 3, 2015));
    EXPECT_EQ(employee.yearsOfService(Date(15, 6, 2026)), 11);
    EXPECT_EQ(employee.yearsOfService(Date(1, 2, 2026)), 10);
    EXPECT_EQ(employee.yearsOfService(Date(1, 3, 2026)), 10);
    EXPECT_EQ(employee.yearsOfService(Date(15, 3, 2026)), 11);
    EXPECT_EQ(employee.yearsOfService(Date(31, 12, 2014)), 0);
}

// ---------------------------------------------------------------------
// Pilot
// ---------------------------------------------------------------------

TEST(PeoplePilot, DefaultsAndGetters) {
    Pilot pilot;
    EXPECT_TRUE(pilot.getLicenseNumber().empty());
    EXPECT_EQ(pilot.getFlightHours(), 0);
    EXPECT_EQ(pilot.getRank(), "First Officer");
    EXPECT_FALSE(pilot.isCaptain());
    EXPECT_THROW(pilot.canFly(makeAircraftType()), InvalidLicenseException);

    Pilot licensed(makeEmployee("EMP-P1"), "PPL-123", 4500, "Captain");
    EXPECT_EQ(licensed.getLicenseNumber(), "PPL-123");
    EXPECT_EQ(licensed.getFlightHours(), 4500);
    EXPECT_EQ(licensed.getRank(), "Captain");
    EXPECT_TRUE(licensed.isCaptain());
}

TEST(PeoplePilot, TypeRatingsAndCanFly) {
    Pilot pilot(makeEmployee("EMP-P2"), "PPL-456", 3000, "First Officer");
    const AircraftType airbus = makeAircraftType("Airbus", "A320");
    const AircraftType boeing = makeAircraftType("Boeing", "B737");
    EXPECT_FALSE(pilot.canFly(airbus));

    pilot.addTypeRating("a320");
    EXPECT_TRUE(pilot.canFly(airbus));
    pilot.addTypeRating("B737");
    EXPECT_TRUE(pilot.canFly(boeing));
    pilot.addTypeRating("");
    pilot.addTypeRating("ALL");
    EXPECT_TRUE(pilot.canFly(makeAircraftType("Embraer", "E190")));
}

TEST(PeoplePilot, HoursRankAndLicense) {
    Pilot pilot(makeEmployee("EMP-P3"), "PPL-789", 1000, "First Officer");
    pilot.addFlightHours(250);
    EXPECT_EQ(pilot.getFlightHours(), 1250);
    EXPECT_THROW(pilot.addFlightHours(-1), InvalidFlightException);

    pilot.upgradeRank();
    EXPECT_EQ(pilot.getRank(), "Captain");
    pilot.upgradeRank();
    EXPECT_EQ(pilot.getRank(), "Senior Captain");
    pilot.upgradeRank();
    EXPECT_EQ(pilot.getRank(), "Senior Captain");
    EXPECT_TRUE(pilot.isCaptain());

    EXPECT_TRUE(pilot.renewLicense(Date(1, 1, 2027)));
    EXPECT_THROW(pilot.renewLicense(Date(31, 2, 2026)), InvalidLicenseException);

    Pilot unlicensed;
    EXPECT_THROW(unlicensed.renewLicense(Date(1, 1, 2027)), InvalidLicenseException);
}

// ---------------------------------------------------------------------
// FlightAttendant
// ---------------------------------------------------------------------

TEST(PeopleFlightAttendant, DefaultsAndLanguages) {
    FlightAttendant attendant;
    EXPECT_EQ(attendant.getRank(), "Junior");
    EXPECT_TRUE(attendant.getLanguages().empty());
    EXPECT_FALSE(attendant.canSpeak("English"));

    attendant.addLanguage("English");
    attendant.addLanguage("ENGLISH");
    attendant.addLanguage("Russian");
    EXPECT_EQ(attendant.getLanguages().size(), 2U);
    EXPECT_TRUE(attendant.canSpeak("english"));
    EXPECT_TRUE(attendant.canSpeak("RUSSIAN"));
    EXPECT_FALSE(attendant.canSpeak("French"));
    EXPECT_THROW(attendant.addLanguage(""), InvalidPassengerDataException);
}

TEST(PeopleFlightAttendant, CabinAssignmentAndSeniority) {
    FlightAttendant junior(makeEmployee("EMP-FA1"), "Junior");
    EXPECT_TRUE(junior.assignToCabin(1));
    EXPECT_TRUE(junior.assignToCabin(4));
    EXPECT_THROW(junior.assignToCabin(0), InvalidFlightException);
    EXPECT_THROW(junior.assignToCabin(5), InvalidFlightException);
    EXPECT_FALSE(junior.isSenior());

    FlightAttendant senior(makeEmployee("EMP-FA2"), "Senior");
    EXPECT_TRUE(senior.isSenior());
    EXPECT_EQ(senior.getRank(), "Senior");

    FlightAttendant purser(makeEmployee("EMP-FA3"), "Purser");
    EXPECT_TRUE(purser.isSenior());
}

// ---------------------------------------------------------------------
// Mechanic
// ---------------------------------------------------------------------

TEST(PeopleMechanic, DefaultsAndCertificates) {
    Mechanic mechanic;
    EXPECT_TRUE(mechanic.getSpecialization().empty());
    mechanic.certify("ALL");
    EXPECT_TRUE(mechanic.canService(makeAircraftType("Boeing", "B737")));
    EXPECT_THROW(mechanic.certify(""), InvalidLicenseException);

    Mechanic airframes(makeEmployee("EMP-M1"), "Airframes");
    EXPECT_EQ(airframes.getSpecialization(), "Airframes");
    EXPECT_FALSE(airframes.canService(makeAircraftType()));
    airframes.certify("Airbus");
    EXPECT_TRUE(airframes.canService(makeAircraftType("Airbus", "A350")));
    airframes.certify("a320");
    EXPECT_TRUE(airframes.canService(makeAircraftType("Boeing", "A320")));
}

TEST(PeopleMechanic, Inspection) {
    Mechanic mechanic(makeEmployee("EMP-M2"), "Airframes");
    const AircraftType type = makeAircraftType();
    FuelTank tank(24000.0);
    Airliner aircraft("RA-73701", type, 2019, tank, {"Economy", "Business"}, "Wi-Fi");
    EXPECT_TRUE(mechanic.inspect(aircraft));

    aircraft.sendToMaintenance();
    EXPECT_TRUE(mechanic.inspect(aircraft));

    Airliner inFlight("RA-73702", type, 2020, tank, {"Economy"}, "Wi-Fi");
    Flight flight = makeFlight("SU-200", &inFlight);
    inFlight.assignToFlight(flight);
    EXPECT_FALSE(mechanic.inspect(inFlight));
}

// ---------------------------------------------------------------------
// Dispatcher
// ---------------------------------------------------------------------

TEST(PeopleDispatcher, DefaultsAndShift) {
    Dispatcher dispatcher;
    EXPECT_EQ(dispatcher.getShift(), "Day");
    EXPECT_TRUE(dispatcher.getRadioCallsign().empty());
    EXPECT_TRUE(dispatcher.isOnShift("Day"));
    EXPECT_FALSE(dispatcher.isOnShift("Night"));

    Dispatcher night(makeEmployee("EMP-D1"), "Night", "RADIO-7");
    EXPECT_EQ(night.getShift(), "Night");
    EXPECT_EQ(night.getRadioCallsign(), "RADIO-7");
    EXPECT_TRUE(night.isOnShift("Night"));
}

TEST(PeopleDispatcher, AssignAndReleaseFlight) {
    Dispatcher dispatcher(makeEmployee("EMP-D2"), "Day", "RADIO-1");
    Pilot captain(makeEmployee("EMP-C1"), "PPL-C1", 8000, "Captain");
    Crew crew(1);
    Flight firstFlight = makeFlight("SU-101");
    EXPECT_THROW(dispatcher.assignFlight(firstFlight, crew), CrewUnavailableException);

    crew.setCaptain(&captain);
    EXPECT_TRUE(crew.isComplete());
    EXPECT_TRUE(dispatcher.assignFlight(firstFlight, crew));
    EXPECT_EQ(firstFlight.getStatus(), "CrewAssigned");

    dispatcher.releaseFlight(firstFlight);
    EXPECT_EQ(firstFlight.getStatus(), "Scheduled");

    Flight cancelledFlight = makeFlight("SU-102");
    cancelledFlight.cancel();
    EXPECT_THROW(dispatcher.assignFlight(cancelledFlight, crew), InvalidFlightException);
    EXPECT_THROW(dispatcher.releaseFlight(cancelledFlight), InvalidFlightException);
}

TEST(PeopleDispatcher, EmergencyHandling) {
    Dispatcher dispatcher(makeEmployee("EMP-D3"), "Day", "RADIO-2");
    IncidentReport minor(nullptr, 2, "Turbulence");
    dispatcher.handleEmergency(minor);
    EXPECT_EQ(dispatcher.getRadioCallsign(), "RADIO-2");

    IncidentReport critical(nullptr, 4, "Engine failure");
    dispatcher.handleEmergency(critical);
    EXPECT_EQ(dispatcher.getRadioCallsign(), "EMERGENCY");
}

// ---------------------------------------------------------------------
// Passenger
// ---------------------------------------------------------------------

TEST(PeoplePassenger, DefaultsProfileAndDocuments) {
    static_assert(std::is_base_of<Person, Passenger>::value,
                  "Passenger must derive from Person");

    Passenger passenger;
    EXPECT_DOUBLE_EQ(passenger.getBaggageAllowance(), 23.0);
    EXPECT_EQ(passenger.getLoyaltyAccount(), nullptr);
    EXPECT_TRUE(passenger.getPreferences().empty());

    Passenger traveller = makePassenger(30.0);
    EXPECT_DOUBLE_EQ(traveller.getBaggageAllowance(), 30.0);
    traveller.requestSpecialAssistance("Wheelchair");
    EXPECT_EQ(traveller.getPreferences(), "Wheelchair");
    EXPECT_TRUE(traveller.hasValidDocuments(Date(15, 6, 2026)));
    EXPECT_FALSE(traveller.hasValidDocuments(Date(1, 1, 2040)));

    Person& person = traveller;
    EXPECT_EQ(person.fullName(), "Ivan Petrov");
}

TEST(PeoplePassenger, MilesWithoutAccountThrow) {
    Passenger passenger = makePassenger();
    Ticket ticket;
    EXPECT_THROW(passenger.addMiles(100), BookingException);
    EXPECT_THROW(passenger.redeemMiles(100), BookingException);
    EXPECT_THROW(passenger.upgradeClass(ticket), BookingException);
}

TEST(PeoplePassenger, LoyaltyMilesAndUpgrade) {
    Passenger passenger = makePassenger();
    LoyaltyAccount account(&passenger, Date(1, 1, 2026));
    passenger.linkLoyaltyAccount(&account);
    EXPECT_EQ(passenger.getLoyaltyAccount(), &account);

    passenger.addMiles(6000);
    EXPECT_EQ(account.getMiles(), 6000);
    EXPECT_TRUE(passenger.redeemMiles(2000));
    EXPECT_EQ(account.getMiles(), 4000);
    EXPECT_FALSE(passenger.redeemMiles(100000));

    Ticket ticket(&passenger, nullptr, nullptr, "Economy", Money(1000.0, "RUB"));
    EXPECT_THROW(passenger.upgradeClass(ticket), InsufficientFundsException);
    passenger.addMiles(2000);
    EXPECT_TRUE(passenger.upgradeClass(ticket));
    EXPECT_EQ(ticket.getTravelClass(), "Comfort");
    EXPECT_EQ(account.getMiles(), 1000);
}

// ---------------------------------------------------------------------
// Crew
// ---------------------------------------------------------------------

TEST(PeopleCrew, DefaultsAndMinimumSize) {
    Crew crew;
    EXPECT_EQ(crew.getMinSize(), 2);
    EXPECT_EQ(crew.getCaptain(), nullptr);
    EXPECT_TRUE(crew.getMembers().empty());
    EXPECT_FALSE(crew.isComplete());

    Crew single(0);
    EXPECT_EQ(single.getMinSize(), 1);
    Crew expanded(5);
    EXPECT_EQ(expanded.getMinSize(), 5);
}

TEST(PeopleCrew, MembersManagement) {
    Pilot first(makeEmployee("EMP-1"), "PPL-1", 1000, "Captain");
    Pilot second(makeEmployee("EMP-2"), "PPL-2", 2000, "First Officer");
    Crew crew(2);
    crew.addMember(&first);
    crew.addMember(&first);
    EXPECT_EQ(crew.getMembers().size(), 1U);
    crew.addMember(&second);
    EXPECT_EQ(crew.getMembers().size(), 2U);

    EXPECT_EQ(crew.findMember("EMP-1"), static_cast<Employee*>(&first));
    EXPECT_EQ(crew.findMember("EMP-2"), static_cast<Employee*>(&second));
    EXPECT_EQ(crew.findMember("EMP-404"), nullptr);
    EXPECT_THROW(crew.addMember(nullptr), CrewUnavailableException);

    EXPECT_TRUE(crew.removeMember("EMP-1"));
    EXPECT_EQ(crew.getMembers().size(), 1U);
    EXPECT_FALSE(crew.removeMember("EMP-1"));
}

TEST(PeopleCrew, CaptainCompletenessAndFlightHours) {
    Pilot captain(makeEmployee("EMP-C1"), "PPL-C1", 4000, "Captain");
    Pilot officer(makeEmployee("EMP-C2"), "PPL-C2", 1500, "First Officer");
    FlightAttendant attendant(makeEmployee("EMP-C3"), "Senior");
    Crew crew(2);
    EXPECT_THROW(crew.setCaptain(nullptr), CrewUnavailableException);

    crew.setCaptain(&captain);
    EXPECT_EQ(crew.getCaptain(), &captain);
    EXPECT_EQ(crew.getMembers().size(), 1U);
    EXPECT_FALSE(crew.isComplete());

    crew.addMember(&officer);
    crew.addMember(&attendant);
    EXPECT_TRUE(crew.isComplete());
    EXPECT_EQ(crew.totalFlightHours(), 5500);
    EXPECT_EQ(crew.getMembers().size(), 3U);

    EXPECT_TRUE(crew.removeMember("EMP-C1"));
    EXPECT_EQ(crew.getCaptain(), nullptr);
    EXPECT_FALSE(crew.isComplete());
}

// ---------------------------------------------------------------------
// CrewAssignment
// ---------------------------------------------------------------------

TEST(PeopleCrewAssignment, DefaultsAndValidation) {
    CrewAssignment assignment;
    EXPECT_EQ(assignment.getCrew(), nullptr);
    EXPECT_EQ(assignment.getFlight(), nullptr);
    EXPECT_TRUE(assignment.getRole().empty());
    EXPECT_FALSE(assignment.isActive());
    EXPECT_THROW(assignment.confirm(), CrewUnavailableException);
    assignment.release();
    EXPECT_FALSE(assignment.isActive());

    Crew crew(1);
    Flight flight = makeFlight("SU-300");
    CrewAssignment pending(&crew, &flight, "Captain", Date(10, 6, 2026));
    EXPECT_EQ(pending.getCrew(), &crew);
    EXPECT_EQ(pending.getFlight(), &flight);
    EXPECT_EQ(pending.getRole(), "Captain");
    EXPECT_THROW(pending.confirm(), CrewUnavailableException);
}

TEST(PeopleCrewAssignment, ConfirmReleaseAndStatus) {
    Pilot captain(makeEmployee("EMP-C4"), "PPL-C4", 6000, "Captain");
    Crew crew(1);
    crew.setCaptain(&captain);

    Flight flight = makeFlight("SU-301");
    CrewAssignment assignment(&crew, &flight, "Captain", Date(10, 6, 2026));
    EXPECT_TRUE(assignment.confirm());
    EXPECT_TRUE(assignment.isActive());

    assignment.release();
    EXPECT_FALSE(assignment.isActive());

    EXPECT_TRUE(assignment.confirm());
    flight.cancel();
    EXPECT_FALSE(assignment.isActive());
}
