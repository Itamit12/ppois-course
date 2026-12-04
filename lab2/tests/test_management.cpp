/**
 * @file test_management.cpp
 * @brief Unit tests for departments, hubs, maintenance, logs, incidents and reports.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

using namespace airline;

namespace {

Passport makePassport() {
    return Passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                    "Russian");
}

ContactInfo makeContact() {
    return ContactInfo("+7-900-123-45-67", "test@example.com", "+7-900-765-43-21");
}

Person makePerson() {
    return Person("Ivan", "Petrov", Date(1, 1, 1990), makePassport(), makeContact());
}

Employee makeEmployee(const std::string& id, double salary) {
    return Employee(makePerson(), id, Date(1, 3, 2015), salary, "Operations");
}

Pilot makePilot(const std::string& id, int flightHours) {
    return Pilot(makeEmployee(id, 200000.0), "PPL-" + id, flightHours, "Captain");
}

FlightAttendant makeAttendant(const std::string& id) {
    return FlightAttendant(makeEmployee(id, 100000.0), "Senior");
}

Mechanic makeMechanic(const std::string& id) {
    return Mechanic(makeEmployee(id, 150000.0), "Airframes");
}

AircraftType makeAircraftType() {
    return AircraftType("Airbus", "A320", 180, 6000.0, 3.5);
}

Airliner makeAircraft(const std::string& registration) {
    return Airliner(registration, makeAircraftType(), 2019, FuelTank(24000.0),
                    {"Economy", "Business"}, "Wi-Fi");
}

Airport makeAirport(const std::string& code, const std::string& city) {
    const Address address("Main Street", city, "Russia", "000001", 55.0, 37.0);
    return Airport(code, "Airport " + code, city, address, true);
}

Flight makeFlight(FlightRoute* route, Aircraft* aircraft, const std::string& number) {
    return Flight(number, route, Date(15, 6, 2026), Date(15, 6, 2026),
                  "09:00", "10:30", aircraft, 7500.0);
}

Crew makeCrew(Pilot* pilot, Employee* member) {
    Crew crew(2);
    crew.setCaptain(pilot);
    crew.addMember(member);
    return crew;
}

struct FlightFixture {
    Airport origin = makeAirport("SVO", "Moscow");
    Airport destination = makeAirport("LED", "Saint Petersburg");
    FlightRoute route{&origin, &destination};
    Airliner aircraft = makeAircraft("RA-73701");
    Flight flight = makeFlight(&route, &aircraft, "SU-100");
};

} // namespace

TEST(ManagementDepartment, PayrollAndBudget) {
    Department department("Flight Ops", 250000.0);
    Employee first = makeEmployee("EMP-1", 200000.0);
    Employee second = makeEmployee("EMP-2", 100000.0);

    EXPECT_EQ(department.getName(), "Flight Ops");
    EXPECT_DOUBLE_EQ(department.getBudget(), 250000.0);
    EXPECT_TRUE(department.getEmployees().empty());

    department.addEmployee(&first);
    department.addEmployee(&second);

    EXPECT_EQ(department.getEmployees().size(), 2U);
    EXPECT_DOUBLE_EQ(department.totalSalary(), 300000.0);
    EXPECT_TRUE(department.isOverBudget());
    EXPECT_EQ(department.findEmployee("EMP-2"), &second);
    EXPECT_EQ(department.findEmployee("EMP-404"), nullptr);
}

TEST(ManagementDepartment, EmptyDefaults) {
    Department department;

    EXPECT_TRUE(department.getName().empty());
    EXPECT_DOUBLE_EQ(department.getBudget(), 0.0);
    EXPECT_DOUBLE_EQ(department.totalSalary(), 0.0);
    EXPECT_FALSE(department.isOverBudget());
    EXPECT_THROW(department.addEmployee(nullptr), AirlineException);
}

TEST(ManagementHub, ShareAndDescription) {
    Airport airport = makeAirport("SVO", "Moscow");
    Hub hub(&airport, 0.4, 120);

    EXPECT_EQ(hub.getAirport(), &airport);
    EXPECT_DOUBLE_EQ(hub.getShare(), 0.4);
    EXPECT_EQ(hub.getDailyFlights(), 120);
    EXPECT_FALSE(hub.isPrimary());

    hub.increaseShare(0.2);
    EXPECT_DOUBLE_EQ(hub.getShare(), 0.6);
    EXPECT_TRUE(hub.isPrimary());

    hub.increaseShare(0.9);
    EXPECT_DOUBLE_EQ(hub.getShare(), 1.0);
    EXPECT_EQ(hub.describe(), "SVO: 100% of traffic, 120 daily flights");
    EXPECT_THROW(hub.increaseShare(-0.1), AirlineException);
}

TEST(ManagementHub, DefaultsWithoutAirport) {
    const Hub hub;

    EXPECT_EQ(hub.getAirport(), nullptr);
    EXPECT_DOUBLE_EQ(hub.getShare(), 0.0);
    EXPECT_EQ(hub.getDailyFlights(), 0);
    EXPECT_FALSE(hub.isPrimary());
    EXPECT_EQ(hub.describe(), "N/A: 0% of traffic, 0 daily flights");
}

TEST(ManagementMaintenanceRecord, OverdueCostAndDescription) {
    Airliner aircraft = makeAircraft("RA-73701");
    Mechanic mechanic = makeMechanic("EMP-3");
    MaintenanceRecord record(&aircraft, &mechanic, Date(1, 1, 2026), "A-check",
                             Money(50000.0, "RUB"));

    EXPECT_EQ(record.getAircraft(), &aircraft);
    EXPECT_EQ(record.getMechanic(), &mechanic);
    EXPECT_TRUE(record.getDate().isSameDay(Date(1, 1, 2026)));
    EXPECT_EQ(record.getType(), "A-check");
    EXPECT_FALSE(record.isCompleted());
    EXPECT_DOUBLE_EQ(record.getCost().getAmount(), 50000.0);
    EXPECT_DOUBLE_EQ(record.calculateCost().getAmount(), 50000.0);
    EXPECT_FALSE(record.isOverdue(Date(15, 1, 2026)));
    EXPECT_TRUE(record.isOverdue(Date(15, 6, 2026)));
    EXPECT_EQ(record.describe(),
              "A-check for RA-73701 by Ivan Petrov, cost 50000.00 RUB, planned");

    record.complete();
    EXPECT_TRUE(record.isCompleted());
    EXPECT_FALSE(record.isOverdue(Date(15, 6, 2026)));
    EXPECT_EQ(record.describe(),
              "A-check for RA-73701 by Ivan Petrov, cost 50000.00 RUB, completed");
}

TEST(ManagementMaintenanceRecord, DefaultsAndNullComplete) {
    MaintenanceRecord record;

    EXPECT_EQ(record.getAircraft(), nullptr);
    EXPECT_EQ(record.getMechanic(), nullptr);
    EXPECT_EQ(record.getType(), "");
    EXPECT_FALSE(record.isCompleted());
    EXPECT_DOUBLE_EQ(record.getCost().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(record.calculateCost().getAmount(), 0.0);
    EXPECT_EQ(record.describe(), " for N/A by N/A, cost 0.00 RUB, planned");
    EXPECT_THROW(record.complete(), MaintenanceOverdueException);
}

TEST(ManagementMaintenanceSchedule, NextCheckAndPostpone) {
    Airliner aircraft = makeAircraft("RA-73701");
    MaintenanceSchedule schedule(&aircraft, 30, Date(1, 1, 2026));

    EXPECT_EQ(schedule.getAircraft(), &aircraft);
    EXPECT_EQ(schedule.getIntervalDays(), 30);
    EXPECT_TRUE(schedule.getLastCheck().isSameDay(Date(1, 1, 2026)));
    EXPECT_TRUE(schedule.scheduleNext().isSameDay(Date(31, 1, 2026)));
    EXPECT_FALSE(schedule.isDue(Date(30, 1, 2026)));
    EXPECT_TRUE(schedule.isDue(Date(31, 1, 2026)));

    schedule.postpone(10);
    EXPECT_TRUE(schedule.getLastCheck().isSameDay(Date(11, 1, 2026)));
    EXPECT_TRUE(schedule.scheduleNext().isSameDay(Date(10, 2, 2026)));
    EXPECT_THROW(schedule.postpone(-1), AirlineException);
}

TEST(ManagementMaintenanceSchedule, InvalidSchedules) {
    MaintenanceSchedule empty;
    EXPECT_THROW(empty.scheduleNext(), MaintenanceOverdueException);

    Airliner aircraft = makeAircraft("RA-73701");
    MaintenanceSchedule zeroInterval(&aircraft, 0, Date(1, 1, 2026));
    EXPECT_THROW(zeroInterval.scheduleNext(), MaintenanceOverdueException);
}

TEST(ManagementFlightLog, EntriesDurationAndClose) {
    FlightFixture fixture;
    FlightLog log(&fixture.flight);

    EXPECT_EQ(log.getFlight(), &fixture.flight);
    EXPECT_FALSE(log.isClosed());
    EXPECT_EQ(log.duration(), 90);
    EXPECT_EQ(log.summary(), "");
    EXPECT_THROW(log.addEntry(""), InvalidFlightException);

    log.addEntry("Boarding complete");
    log.addEntry("Departed");
    EXPECT_EQ(log.getEntries().size(), 2U);
    EXPECT_EQ(log.summary(), "Boarding complete; Departed");

    log.close();
    EXPECT_TRUE(log.isClosed());
    EXPECT_THROW(log.addEntry("Late entry"), InvalidFlightException);
}

TEST(ManagementFlightLog, Defaults) {
    FlightLog log;

    EXPECT_EQ(log.getFlight(), nullptr);
    EXPECT_EQ(log.duration(), 0);
    EXPECT_FALSE(log.isClosed());
    EXPECT_EQ(log.summary(), "");
    EXPECT_THROW(log.close(), InvalidFlightException);
}

TEST(ManagementIncidentReport, EscalationAndResolution) {
    FlightFixture fixture;
    IncidentReport report(&fixture.flight, 3, "Severe turbulence");

    EXPECT_EQ(report.getFlight(), &fixture.flight);
    EXPECT_EQ(report.getSeverity(), 3);
    EXPECT_EQ(report.getDescription(), "Severe turbulence");
    EXPECT_FALSE(report.isResolved());
    EXPECT_FALSE(report.isCritical());

    report.escalate();
    EXPECT_EQ(report.getSeverity(), 4);
    EXPECT_TRUE(report.isCritical());

    report.escalate();
    EXPECT_EQ(report.getSeverity(), 5);

    report.resolve();
    EXPECT_TRUE(report.isResolved());
    EXPECT_THROW(report.escalate(), AirlineException);
}

TEST(ManagementIncidentReport, Defaults) {
    IncidentReport report;

    EXPECT_EQ(report.getFlight(), nullptr);
    EXPECT_EQ(report.getSeverity(), 0);
    EXPECT_TRUE(report.getDescription().empty());
    EXPECT_FALSE(report.isResolved());
    EXPECT_FALSE(report.isCritical());
}

TEST(ManagementEmergencyProcedure, StepsExecution) {
    EmergencyProcedure procedure("Engine fire", 5);

    EXPECT_EQ(procedure.getType(), "Engine fire");
    EXPECT_EQ(procedure.getDurationMinutes(), 5);
    EXPECT_TRUE(procedure.getSteps().empty());
    EXPECT_FALSE(procedure.isComplete());
    EXPECT_THROW(procedure.execute(), AirlineException);

    procedure.addStep("Cut fuel");
    EXPECT_FALSE(procedure.isComplete());
    procedure.addStep("Activate extinguisher");
    procedure.addStep("Land immediately");

    EXPECT_TRUE(procedure.isComplete());
    EXPECT_EQ(procedure.getSteps().size(), 3U);
    EXPECT_EQ(procedure.execute(),
              "Cut fuel -> Activate extinguisher -> Land immediately");
    EXPECT_THROW(procedure.addStep(""), AirlineException);
}

TEST(ManagementEmergencyProcedure, Defaults) {
    EmergencyProcedure procedure;

    EXPECT_TRUE(procedure.getType().empty());
    EXPECT_EQ(procedure.getDurationMinutes(), 0);
    EXPECT_TRUE(procedure.getSteps().empty());
    EXPECT_FALSE(procedure.isComplete());
    EXPECT_THROW(procedure.execute(), AirlineException);
}

TEST(ManagementRevenueReport, ProfitAndMargin) {
    RevenueReport report("Q2 2026");

    EXPECT_EQ(report.getPeriod(), "Q2 2026");
    EXPECT_DOUBLE_EQ(report.getRevenue().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.getExpenses().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.profit().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.margin(), 0.0);

    report.addRevenue(Money(1000.0, "RUB"));
    report.addExpense(Money(400.0, "RUB"));

    EXPECT_DOUBLE_EQ(report.getRevenue().getAmount(), 1000.0);
    EXPECT_DOUBLE_EQ(report.getExpenses().getAmount(), 400.0);
    EXPECT_DOUBLE_EQ(report.profit().getAmount(), 600.0);
    EXPECT_DOUBLE_EQ(report.margin(), 60.0);

    EXPECT_THROW(report.addRevenue(Money(-1.0, "RUB")), PaymentException);
    EXPECT_THROW(report.addExpense(Money(-1.0, "RUB")), PaymentException);
}

TEST(ManagementRevenueReport, DefaultPeriod) {
    const RevenueReport report;

    EXPECT_EQ(report.getPeriod(), "Current");
    EXPECT_DOUBLE_EQ(report.getRevenue().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.getExpenses().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.profit().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(report.margin(), 0.0);
}

TEST(ManagementCrewRoster, AssignLookupAndCoverage) {
    FlightFixture fixture;
    Pilot pilot = makePilot("EMP-10", 5000);
    FlightAttendant attendant = makeAttendant("EMP-11");
    Crew crew = makeCrew(&pilot, &attendant);
    CrewRoster roster("June 2026");

    EXPECT_EQ(roster.getMonth(), "June 2026");
    EXPECT_TRUE(roster.getAssignments().empty());

    CrewAssignment inactive(&crew, &fixture.flight, "Backup", Date(1, 6, 2026));
    roster.assign(&inactive);
    EXPECT_FALSE(roster.isCovered("SU-100"));
    EXPECT_TRUE(roster.unassign("SU-100"));

    CrewAssignment assignment(&crew, &fixture.flight, "Primary", Date(1, 6, 2026));
    EXPECT_TRUE(assignment.confirm());
    roster.assign(&assignment);

    EXPECT_EQ(roster.getAssignments().size(), 1U);
    EXPECT_TRUE(roster.isCovered("SU-100"));
    EXPECT_EQ(roster.crewForFlight("SU-100"), &crew);
    EXPECT_FALSE(roster.unassign("XX-999"));

    EXPECT_TRUE(roster.unassign("SU-100"));
    EXPECT_FALSE(roster.isCovered("SU-100"));
    EXPECT_TRUE(roster.getAssignments().empty());
    EXPECT_THROW(roster.crewForFlight("SU-100"), FlightNotFoundException);
    EXPECT_FALSE(roster.unassign("SU-100"));
}

TEST(ManagementCrewRoster, InvalidAssignments) {
    CrewRoster roster;

    EXPECT_TRUE(roster.getMonth().empty());
    EXPECT_THROW(roster.assign(nullptr), CrewUnavailableException);

    CrewAssignment empty;
    roster.assign(&empty);
    EXPECT_FALSE(roster.isCovered("SU-100"));
    EXPECT_FALSE(roster.unassign("SU-100"));
    EXPECT_THROW(roster.crewForFlight("SU-100"), FlightNotFoundException);
}

TEST(ManagementAirlineCompany, BasicAggregation) {
    AirlineCompany company("Aeroflot");
    Employee first = makeEmployee("EMP-1", 200000.0);
    Employee second = makeEmployee("EMP-2", 100000.0);
    Airliner aircraft = makeAircraft("RA-73701");
    FlightFixture fixture;
    Hub hub(&fixture.origin, 0.6, 100);

    EXPECT_EQ(company.getName(), "Aeroflot");
    EXPECT_EQ(company.fleetSize(), 0);
    EXPECT_EQ(company.getSchedule().getSeason(), "Summer");
    EXPECT_TRUE(company.getSchedule().getFlights().empty());

    company.hire(&first);
    company.hire(&second);
    company.addAircraft(&aircraft);
    company.addRoute(&fixture.route);
    company.addHub(&hub);

    EXPECT_EQ(company.getEmployees().size(), 2U);
    EXPECT_EQ(company.getFleet().size(), 1U);
    EXPECT_EQ(company.getRoutes().size(), 1U);
    EXPECT_EQ(company.getHubs().size(), 1U);
    EXPECT_EQ(company.fleetSize(), 1);
    EXPECT_EQ(company.findFlights("SVO", "LED").size(), 0U);
    EXPECT_DOUBLE_EQ(company.totalRevenue().getAmount(), 0.0);

    const Money payroll = company.paySalaries();
    EXPECT_DOUBLE_EQ(payroll.getAmount(), 300000.0);
    EXPECT_EQ(payroll.getCurrency(), "RUB");
    EXPECT_DOUBLE_EQ(company.totalRevenue().getAmount(), -300000.0);
}

TEST(ManagementAirlineCompany, DefaultsAndGuards) {
    AirlineCompany company;

    EXPECT_EQ(company.getName(), "Airline");
    EXPECT_EQ(company.fleetSize(), 0);
    EXPECT_TRUE(company.getFleet().empty());
    EXPECT_TRUE(company.getEmployees().empty());
    EXPECT_TRUE(company.getRoutes().empty());
    EXPECT_TRUE(company.getHubs().empty());
    EXPECT_TRUE(company.findFlights("XXX", "YYY").empty());

    EXPECT_THROW(company.hire(nullptr), AirlineException);
    EXPECT_THROW(company.addAircraft(nullptr), AircraftUnavailableException);
    EXPECT_THROW(company.addRoute(nullptr), InvalidRouteException);
    EXPECT_THROW(company.addHub(nullptr), AirlineException);

    EXPECT_DOUBLE_EQ(company.paySalaries().getAmount(), 0.0);
    EXPECT_DOUBLE_EQ(company.totalRevenue().getAmount(), 0.0);
}
