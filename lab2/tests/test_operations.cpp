/**
 * @file test_operations.cpp
 * @brief Unit tests for the airline operations module: airports, routes,
 *        flights, schedules, plans, runways, gates, terminals, weather and
 *        navigation.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

#include <string>

using namespace airline;

namespace {

Address makeAddress(const std::string& city, double latitude, double longitude) {
    return Address("Airport road 1", city, "Russia", "101000", latitude, longitude);
}

Airport makeAirport(const std::string& code, const std::string& name,
                    const std::string& city, double latitude, double longitude,
                    bool international = true) {
    return Airport(code, name, city, makeAddress(city, latitude, longitude), international);
}

Passenger makePassenger(const std::string& firstName, const std::string& lastName) {
    const Passport passport("4510123456", "MVD", Date(1, 1, 2020), Date(1, 1, 2030),
                            "Russian");
    const Person person(firstName, lastName, Date(1, 1, 1990), passport, ContactInfo());
    return Passenger(person, 23.0);
}

AircraftType makeType(int seatCapacity) {
    return AircraftType("Boeing", "737", seatCapacity, 6000.0, 3.2);
}

Airliner makeAirliner(int seatCapacity) {
    return Airliner("RA-00001", makeType(seatCapacity), 2020, FuelTank(20000.0),
                    {"Economy"}, "None");
}

Flight makeFlight(const std::string& number, FlightRoute* route, Aircraft* aircraft,
                  const std::string& departureTime = "09:00",
                  const std::string& arrivalTime = "10:30",
                  const Date& date = Date(15, 6, 2026)) {
    return Flight(number, route, date, date, departureTime, arrivalTime, aircraft, 1000.0);
}

struct Airports {
    Airport origin = makeAirport("SVO", "Sheremetyevo", "Moscow", 55.9726, 37.4146);
    Airport destination = makeAirport("LED", "Pulkovo", "Saint Petersburg", 59.8003, 30.2625);
};

} // namespace

TEST(OperationsAirport, ConstructionAndCodeValidation) {
    Airports airports;
    const Airport& airport = airports.origin;

    EXPECT_EQ(airport.getCode(), "SVO");
    EXPECT_EQ(airport.getName(), "Sheremetyevo");
    EXPECT_EQ(airport.getCity(), "Moscow");
    EXPECT_EQ(airport.getAddress().getCity(), "Moscow");
    EXPECT_TRUE(airport.isInternational());
    EXPECT_TRUE(airport.validateCode());
    EXPECT_EQ(airport.localName(), "Sheremetyevo (Moscow)");

    const Airport domestic = makeAirport("VKO", "Vnukovo", "Moscow", 55.5915, 37.2615, false);
    EXPECT_FALSE(domestic.isInternational());

    EXPECT_FALSE(makeAirport("svo", "Bad", "Moscow", 0.0, 0.0).validateCode());
    EXPECT_FALSE(makeAirport("SV", "Bad", "Moscow", 0.0, 0.0).validateCode());
    EXPECT_FALSE(makeAirport("SVO1", "Bad", "Moscow", 0.0, 0.0).validateCode());

    const Airport empty;
    EXPECT_EQ(empty.getCode(), "");
    EXPECT_FALSE(empty.isInternational());
    EXPECT_FALSE(empty.validateCode());
    EXPECT_EQ(empty.localName(), " ()");
}

TEST(OperationsAirport, DistanceBetweenAirports) {
    Airports airports;

    const double distance = airports.origin.distanceTo(airports.destination);
    EXPECT_NEAR(distance, 599.3, 2.0);
    EXPECT_DOUBLE_EQ(airports.origin.distanceTo(airports.origin), 0.0);
}

TEST(OperationsFlightRoute, DistanceDurationAndWaypoints) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);

    EXPECT_EQ(route.getOrigin(), &airports.origin);
    EXPECT_EQ(route.getDestination(), &airports.destination);
    EXPECT_GT(route.getDistance(), 500.0);
    EXPECT_TRUE(route.isDirect());
    EXPECT_TRUE(route.getWaypoints().empty());

    EXPECT_NEAR(route.estimateDuration(800.0), route.getDistance() / 800.0, 1e-9);
    EXPECT_THROW(route.estimateDuration(0.0), InvalidRouteException);
    EXPECT_THROW(route.estimateDuration(-100.0), InvalidRouteException);

    route.addWaypoint("Tver");
    EXPECT_FALSE(route.isDirect());
    ASSERT_EQ(route.getWaypoints().size(), 1u);
    EXPECT_EQ(route.getWaypoints().front(), "Tver");
    EXPECT_THROW(route.addWaypoint(""), InvalidRouteException);
}

TEST(OperationsFlightRoute, EmptyRouteDefaults) {
    FlightRoute route;

    EXPECT_EQ(route.getOrigin(), nullptr);
    EXPECT_EQ(route.getDestination(), nullptr);
    EXPECT_DOUBLE_EQ(route.calculateDistance(), 0.0);
    EXPECT_DOUBLE_EQ(route.getDistance(), 0.0);
    EXPECT_NEAR(route.estimateDuration(500.0), 0.0, 1e-9);
    EXPECT_THROW(route.estimateDuration(0.0), InvalidRouteException);
}

TEST(OperationsFlight, DurationCalculation) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);

    const Flight regular = makeFlight("SU-100", &route, nullptr, "09:00", "10:30");
    EXPECT_EQ(regular.durationMinutes(), 90);

    const Flight overnight = makeFlight("SU-101", &route, nullptr, "23:30", "01:15");
    EXPECT_EQ(overnight.durationMinutes(), 105);

    const Flight badMinutes = makeFlight("SU-102", &route, nullptr, "09:00", "10:60");
    EXPECT_EQ(badMinutes.durationMinutes(), 0);

    const Flight badHours = makeFlight("SU-103", &route, nullptr, "24:00", "10:30");
    EXPECT_EQ(badHours.durationMinutes(), 0);

    const Flight tooShort = makeFlight("SU-104", &route, nullptr, "0900", "10:30");
    EXPECT_EQ(tooShort.durationMinutes(), 0);

    const Flight badSeparator = makeFlight("SU-105", &route, nullptr, "09-00", "10:30");
    EXPECT_EQ(badSeparator.durationMinutes(), 0);
}

TEST(OperationsFlight, SeatsLoadFactorAndPrice) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Airliner plane = makeAirliner(180);
    Flight flight = makeFlight("SU-110", &route, &plane);

    EXPECT_EQ(flight.getNumber(), "SU-110");
    EXPECT_EQ(flight.getRoute(), &route);
    EXPECT_EQ(flight.getDepartureDate().toString(), "15.06.2026");
    EXPECT_EQ(flight.getArrivalDate().toString(), "15.06.2026");
    EXPECT_EQ(flight.getDepartureTime(), "09:00");
    EXPECT_EQ(flight.getArrivalTime(), "10:30");
    EXPECT_EQ(flight.getAircraft(), &plane);
    EXPECT_EQ(flight.getStatus(), "Scheduled");
    EXPECT_DOUBLE_EQ(flight.getBasePrice(), 1000.0);
    EXPECT_EQ(flight.getBookedSeats(), 0);
    EXPECT_EQ(flight.getDelayMinutes(), 0);
    EXPECT_EQ(flight.availableSeats(), 180);
    EXPECT_DOUBLE_EQ(flight.loadFactor(), 0.0);

    Passenger first = makePassenger("Ivan", "Petrov");
    EXPECT_TRUE(flight.boardPassenger(first));
    EXPECT_EQ(flight.availableSeats(), 179);
    EXPECT_NEAR(flight.loadFactor(), 100.0 / 180.0, 1e-9);

    EXPECT_DOUBLE_EQ(flight.priceWithTax(20.0), 1200.0);
    EXPECT_THROW(flight.priceWithTax(-5.0), AirlineException);

    Airliner noSeats = makeAirliner(0);
    Flight emptyCapacity = makeFlight("SU-111", &route, &noSeats);
    EXPECT_DOUBLE_EQ(emptyCapacity.loadFactor(), 0.0);

    Flight withoutAircraft = makeFlight("SU-112", &route, nullptr);
    EXPECT_EQ(withoutAircraft.availableSeats(), 0);
    EXPECT_DOUBLE_EQ(withoutAircraft.loadFactor(), 0.0);
}

TEST(OperationsFlight, DelayCancelAndStatus) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Flight flight = makeFlight("SU-120", &route, nullptr);

    EXPECT_FALSE(flight.isDelayed());
    flight.delay(15);
    EXPECT_TRUE(flight.isDelayed());
    EXPECT_EQ(flight.getDelayMinutes(), 15);
    EXPECT_EQ(flight.getStatus(), "Delayed");
    flight.delay(10);
    EXPECT_EQ(flight.getDelayMinutes(), 25);
    EXPECT_THROW(flight.delay(-1), InvalidFlightException);

    flight.cancel();
    EXPECT_EQ(flight.getStatus(), "Cancelled");

    Flight inFlight = makeFlight("SU-121", &route, nullptr);
    inFlight.setStatus("InFlight");
    EXPECT_EQ(inFlight.getStatus(), "InFlight");
    EXPECT_THROW(inFlight.cancel(), InvalidFlightException);

    EXPECT_THROW(inFlight.setStatus(""), InvalidFlightException);
    inFlight.setStatus("Boarding");
    EXPECT_EQ(inFlight.getStatus(), "Boarding");
}

TEST(OperationsFlight, BoardingErrors) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Airliner singleSeat = makeAirliner(1);
    Flight flight = makeFlight("SU-130", &route, &singleSeat);

    Passenger first = makePassenger("Ivan", "Petrov");
    Passenger second = makePassenger("Anna", "Sidorova");
    EXPECT_TRUE(flight.boardPassenger(first));
    EXPECT_EQ(flight.availableSeats(), 0);
    EXPECT_THROW(flight.boardPassenger(second), SeatUnavailableException);

    Flight cancelledFlight = makeFlight("SU-131", &route, &singleSeat);
    cancelledFlight.cancel();
    EXPECT_THROW(cancelledFlight.boardPassenger(first), InvalidFlightException);
}

TEST(OperationsFlightSchedule, AddRemoveAndLookup) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    FlightRoute originOnly(&airports.origin, nullptr);
    FlightRoute emptyRoute;

    Flight scheduled = makeFlight("SU-140", &route, nullptr);
    Flight second = makeFlight("SU-141", &route, nullptr);
    Flight cancelledFlight = makeFlight("SU-142", &route, nullptr);
    cancelledFlight.cancel();
    Flight duplicate = makeFlight("SU-140", &route, nullptr);
    Flight noRoute = makeFlight("SU-143", nullptr, nullptr);
    Flight noDestination = makeFlight("SU-144", &originOnly, nullptr);
    Flight noOrigin = makeFlight("SU-145", &emptyRoute, nullptr);

    FlightSchedule schedule("Winter");
    EXPECT_EQ(schedule.getSeason(), "Winter");
    EXPECT_TRUE(schedule.getFlights().empty());
    EXPECT_THROW(schedule.addFlight(nullptr), InvalidFlightException);

    schedule.addFlight(&scheduled);
    schedule.addFlight(&second);
    schedule.addFlight(&cancelledFlight);
    schedule.addFlight(&noRoute);
    schedule.addFlight(&noDestination);
    schedule.addFlight(&noOrigin);
    EXPECT_EQ(schedule.getFlights().size(), 6u);
    EXPECT_THROW(schedule.addFlight(&duplicate), InvalidFlightException);

    const std::vector<Flight*> found = schedule.findFlights("SVO", "LED");
    ASSERT_EQ(found.size(), 2u);
    EXPECT_EQ(found.front(), &scheduled);
    EXPECT_EQ(found.back(), &second);

    EXPECT_FALSE(schedule.removeFlight("SU-999"));
    EXPECT_TRUE(schedule.removeFlight("SU-140"));
    EXPECT_EQ(schedule.getFlights().size(), 5u);
    EXPECT_FALSE(schedule.removeFlight("SU-140"));

    FlightSchedule defaultSchedule;
    EXPECT_EQ(defaultSchedule.getSeason(), "Summer");
    EXPECT_TRUE(defaultSchedule.getFlights().empty());
}

TEST(OperationsFlightSchedule, FlightsOnAndConflicts) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Airliner plane = makeAirliner(180);

    Flight morning = makeFlight("SU-150", &route, &plane, "08:00", "09:30");
    Flight evening = makeFlight("SU-151", &route, &plane, "18:00", "19:30");
    Flight anotherDay = makeFlight("SU-152", &route, &plane, "08:00", "09:30",
                                   Date(16, 6, 2026));
    Flight cancelledFlight = makeFlight("SU-153", &route, &plane, "08:00", "09:30",
                                        Date(17, 6, 2026));
    cancelledFlight.cancel();
    Flight withoutAircraft = makeFlight("SU-154", &route, nullptr, "08:00", "09:30",
                                        Date(18, 6, 2026));
    Flight cancelledDayQuery = makeFlight("SU-155", &route, &plane, "12:00", "13:30",
                                          Date(17, 6, 2026));

    FlightSchedule schedule;
    schedule.addFlight(&morning);
    schedule.addFlight(&evening);
    schedule.addFlight(&anotherDay);
    schedule.addFlight(&cancelledFlight);
    schedule.addFlight(&withoutAircraft);

    EXPECT_TRUE(schedule.hasConflict(evening));
    EXPECT_FALSE(schedule.hasConflict(anotherDay));
    EXPECT_FALSE(schedule.hasConflict(withoutAircraft));
    EXPECT_FALSE(schedule.hasConflict(cancelledDayQuery));

    FlightSchedule singleFlightSchedule;
    singleFlightSchedule.addFlight(&morning);
    EXPECT_FALSE(singleFlightSchedule.hasConflict(morning));

    const std::vector<Flight*> onDate = schedule.flightsOn(Date(15, 6, 2026));
    ASSERT_EQ(onDate.size(), 2u);
    EXPECT_EQ(onDate.front(), &morning);
    EXPECT_EQ(onDate.back(), &evening);
    EXPECT_TRUE(schedule.flightsOn(Date(1, 1, 2027)).empty());
}

TEST(OperationsFlightPlan, FuelApprovalAndValidity) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Flight flight = makeFlight("SU-160", &route, nullptr);

    FlightPlan plan(&flight, &route, 11000.0);
    EXPECT_EQ(plan.getFlight(), &flight);
    EXPECT_EQ(plan.getRoute(), &route);
    EXPECT_DOUBLE_EQ(plan.getCruiseAltitude(), 11000.0);
    EXPECT_DOUBLE_EQ(plan.getFuelRequired(), 0.0);
    EXPECT_FALSE(plan.isApproved());
    EXPECT_FALSE(plan.isValid());
    EXPECT_THROW(plan.approve(), InvalidFlightException);

    const double fuel = plan.calculateFuel();
    EXPECT_NEAR(fuel, route.getDistance() * 4.2, 1e-6);
    EXPECT_GT(fuel, 0.0);
    EXPECT_TRUE(plan.isValid());
    EXPECT_TRUE(plan.approve());
    EXPECT_TRUE(plan.isApproved());
    plan.reject();
    EXPECT_FALSE(plan.isApproved());

    FlightPlan defaultPlan;
    EXPECT_EQ(defaultPlan.getFlight(), nullptr);
    EXPECT_EQ(defaultPlan.getRoute(), nullptr);
    EXPECT_DOUBLE_EQ(defaultPlan.getCruiseAltitude(), 10000.0);
    EXPECT_FALSE(defaultPlan.isValid());
    EXPECT_THROW(defaultPlan.calculateFuel(), InvalidRouteException);

    FlightPlan zeroAltitude(&flight, &route, 0.0);
    zeroAltitude.calculateFuel();
    EXPECT_FALSE(zeroAltitude.isValid());
    EXPECT_THROW(zeroAltitude.approve(), InvalidFlightException);

    FlightPlan noFlight(nullptr, &route, 10000.0);
    noFlight.calculateFuel();
    EXPECT_FALSE(noFlight.isValid());
    EXPECT_THROW(noFlight.approve(), InvalidFlightException);
}

TEST(OperationsRunway, LandingSuitabilityAndOccupancy) {
    Airliner narrowBody = makeAirliner(180);
    Airliner wideBody = makeAirliner(300);

    Runway runway("09/27", 1800.0, 45.0, "Asphalt");
    EXPECT_EQ(runway.getCode(), "09/27");
    EXPECT_DOUBLE_EQ(runway.getLength(), 1800.0);
    EXPECT_DOUBLE_EQ(runway.getWidth(), 45.0);
    EXPECT_EQ(runway.getSurface(), "Asphalt");
    EXPECT_TRUE(runway.isAvailable());
    EXPECT_TRUE(runway.canLand(narrowBody));
    EXPECT_FALSE(runway.canLand(wideBody));
    EXPECT_TRUE(runway.isSuitable(narrowBody));

    EXPECT_TRUE(runway.occupy());
    EXPECT_FALSE(runway.isAvailable());
    EXPECT_FALSE(runway.occupy());
    EXPECT_FALSE(runway.isSuitable(narrowBody));
    runway.release();
    EXPECT_TRUE(runway.isAvailable());
    EXPECT_TRUE(runway.isSuitable(narrowBody));

    Runway wideRunway("10/28", 3000.0, 60.0, "Concrete");
    EXPECT_TRUE(wideRunway.canLand(wideBody));
    EXPECT_TRUE(wideRunway.isSuitable(wideBody));

    Runway shortRunway("01/19", 1000.0, 45.0, "Grass");
    EXPECT_FALSE(shortRunway.canLand(narrowBody));

    Runway narrowRunway("02/20", 1800.0, 20.0, "Asphalt");
    EXPECT_FALSE(narrowRunway.canLand(narrowBody));

    Runway defaultRunway;
    EXPECT_DOUBLE_EQ(defaultRunway.getLength(), 0.0);
    EXPECT_DOUBLE_EQ(defaultRunway.getWidth(), 0.0);
    EXPECT_TRUE(defaultRunway.isAvailable());
    EXPECT_FALSE(defaultRunway.canLand(narrowBody));
}

TEST(OperationsGate, AssignmentAndWideBody) {
    Airports airports;
    FlightRoute route(&airports.origin, &airports.destination);
    Airliner widePlane = makeAirliner(300);
    Airliner narrowPlane = makeAirliner(180);

    Terminal terminal("B", 5);
    Gate gate("B12", &terminal);
    EXPECT_EQ(gate.getNumber(), "B12");
    EXPECT_EQ(gate.getTerminal(), &terminal);
    EXPECT_EQ(gate.getFlight(), nullptr);
    EXPECT_TRUE(gate.isAvailable());
    EXPECT_FALSE(gate.isOccupied());
    EXPECT_FALSE(gate.supportsWideBody());
    EXPECT_THROW(gate.assignFlight(nullptr), InvalidFlightException);

    Flight wideFlight = makeFlight("SU-170", &route, &widePlane);
    EXPECT_TRUE(gate.assignFlight(&wideFlight));
    EXPECT_EQ(gate.getFlight(), &wideFlight);
    EXPECT_TRUE(gate.isOccupied());
    EXPECT_FALSE(gate.isAvailable());
    EXPECT_TRUE(gate.supportsWideBody());
    EXPECT_THROW(gate.assignFlight(&wideFlight), BookingException);

    gate.release();
    EXPECT_TRUE(gate.isAvailable());
    EXPECT_EQ(gate.getFlight(), nullptr);
    EXPECT_FALSE(gate.isOccupied());

    Flight narrowFlight = makeFlight("SU-171", &route, &narrowPlane);
    gate.assignFlight(&narrowFlight);
    EXPECT_FALSE(gate.supportsWideBody());

    Flight noAircraftFlight = makeFlight("SU-172", &route, nullptr);
    gate.release();
    gate.assignFlight(&noAircraftFlight);
    EXPECT_FALSE(gate.supportsWideBody());

    Gate defaultGate;
    EXPECT_EQ(defaultGate.getNumber(), "");
    EXPECT_EQ(defaultGate.getTerminal(), nullptr);
    EXPECT_EQ(defaultGate.getFlight(), nullptr);
    EXPECT_TRUE(defaultGate.isAvailable());
    EXPECT_FALSE(defaultGate.isOccupied());
    EXPECT_FALSE(defaultGate.supportsWideBody());
}

TEST(OperationsTerminal, GatesAndCapacity) {
    Terminal terminal("C", 2);
    EXPECT_EQ(terminal.getName(), "C");
    EXPECT_EQ(terminal.getCapacity(), 2);
    EXPECT_EQ(terminal.totalCapacity(), 360);
    EXPECT_TRUE(terminal.getGates().empty());
    EXPECT_EQ(terminal.findFreeGate(), nullptr);
    EXPECT_TRUE(terminal.isFull());
    EXPECT_THROW(terminal.addGate(nullptr), AirlineException);

    Gate firstGate("C1", &terminal);
    Gate secondGate("C2", &terminal);
    terminal.addGate(&firstGate);
    terminal.addGate(&secondGate);
    ASSERT_EQ(terminal.getGates().size(), 2u);
    EXPECT_EQ(terminal.findFreeGate(), &firstGate);
    EXPECT_FALSE(terminal.isFull());

    Flight flight = makeFlight("SU-180", nullptr, nullptr);
    firstGate.assignFlight(&flight);
    EXPECT_EQ(terminal.findFreeGate(), &secondGate);
    secondGate.assignFlight(&flight);
    EXPECT_EQ(terminal.findFreeGate(), nullptr);
    EXPECT_TRUE(terminal.isFull());

    Terminal negativeCapacity("D", -5);
    EXPECT_EQ(negativeCapacity.getCapacity(), 0);
    EXPECT_EQ(negativeCapacity.totalCapacity(), 0);

    Terminal defaultTerminal;
    EXPECT_EQ(defaultTerminal.getName(), "");
    EXPECT_EQ(defaultTerminal.getCapacity(), 0);
    EXPECT_TRUE(defaultTerminal.isFull());
}

TEST(OperationsWeatherReport, LandingTakeoffAndSeverity) {
    const WeatherReport clear("Clear", 10.0, 9000.0, 20.0, Date(15, 6, 2026));
    EXPECT_EQ(clear.getCondition(), "Clear");
    EXPECT_DOUBLE_EQ(clear.getWindSpeed(), 10.0);
    EXPECT_DOUBLE_EQ(clear.getVisibility(), 9000.0);
    EXPECT_DOUBLE_EQ(clear.getTemperature(), 20.0);
    EXPECT_TRUE(clear.isSafeForLanding());
    EXPECT_TRUE(clear.isSafeForTakeoff());
    EXPECT_EQ(clear.severity(), 0);

    const WeatherReport windyButSafe("Cloudy", 34.0, 800.0, 15.0, Date(15, 6, 2026));
    EXPECT_TRUE(windyButSafe.isSafeForLanding());
    EXPECT_TRUE(windyButSafe.isSafeForTakeoff());
    EXPECT_EQ(windyButSafe.severity(), 2);

    const WeatherReport windEdge("Clear", 40.0, 500.0, 15.0, Date(15, 6, 2026));
    EXPECT_FALSE(windEdge.isSafeForLanding());
    EXPECT_FALSE(windEdge.isSafeForTakeoff());
    EXPECT_EQ(windEdge.severity(), 2);

    const WeatherReport takeoffWindEdge("Clear", 35.0, 1000.0, 15.0, Date(15, 6, 2026));
    EXPECT_TRUE(takeoffWindEdge.isSafeForLanding());
    EXPECT_FALSE(takeoffWindEdge.isSafeForTakeoff());
    EXPECT_EQ(takeoffWindEdge.severity(), 1);

    const WeatherReport lowVisibility("Fog", 10.0, 499.0, 8.0, Date(15, 6, 2026));
    EXPECT_FALSE(lowVisibility.isSafeForLanding());
    EXPECT_TRUE(lowVisibility.isSafeForTakeoff());
    EXPECT_EQ(lowVisibility.severity(), 1);

    const WeatherReport veryLowVisibility("Fog", 10.0, 299.0, 8.0, Date(15, 6, 2026));
    EXPECT_FALSE(veryLowVisibility.isSafeForLanding());
    EXPECT_FALSE(veryLowVisibility.isSafeForTakeoff());
    EXPECT_EQ(veryLowVisibility.severity(), 1);

    const WeatherReport twoFactors("Rain", 31.0, 999.0, 9.0, Date(15, 6, 2026));
    EXPECT_EQ(twoFactors.severity(), 2);

    const WeatherReport storm("Storm", 55.0, 200.0, 5.0, Date(15, 6, 2026));
    EXPECT_FALSE(storm.isSafeForLanding());
    EXPECT_FALSE(storm.isSafeForTakeoff());
    EXPECT_EQ(storm.severity(), 3);
}

TEST(OperationsWeatherReport, DescribeAndTimestamp) {
    const WeatherReport report("Rain", 12.5, 4500.0, 11.0, Date(1, 3, 2026));
    EXPECT_EQ(report.describe(), "Rain, wind 12.5 km/h, visibility 4500 m, 11 C");
    EXPECT_EQ(report.getTimestamp().toString(), "01.03.2026");

    const WeatherReport defaultReport;
    EXPECT_EQ(defaultReport.getCondition(), "Clear");
    EXPECT_DOUBLE_EQ(defaultReport.getWindSpeed(), 0.0);
    EXPECT_DOUBLE_EQ(defaultReport.getVisibility(), 10000.0);
    EXPECT_DOUBLE_EQ(defaultReport.getTemperature(), 20.0);
    EXPECT_EQ(defaultReport.getTimestamp().toString(), "01.01.2026");
    EXPECT_EQ(defaultReport.severity(), 0);
    EXPECT_EQ(defaultReport.describe(), "Clear, wind 0.0 km/h, visibility 10000 m, 20 C");
}

TEST(OperationsNavigationSystem, WaypointsAndBearing) {
    NavigationSystem nav("2.5", Date(1, 1, 2026));
    EXPECT_EQ(nav.getVersion(), "2.5");
    EXPECT_EQ(nav.getLastUpdate().toString(), "01.01.2026");
    EXPECT_EQ(nav.getWaypointCount(), 0);

    EXPECT_THROW(nav.addWaypoint(0), AirlineException);
    EXPECT_THROW(nav.addWaypoint(-3), AirlineException);
    nav.addWaypoint(4);
    EXPECT_EQ(nav.getWaypointCount(), 4);
    nav.addWaypoint(1);
    EXPECT_EQ(nav.getWaypointCount(), 5);

    EXPECT_NEAR(nav.calculateBearing(0.0, 0.0, 1.0, 0.0), 0.0, 0.01);
    EXPECT_NEAR(nav.calculateBearing(0.0, 0.0, 0.0, 1.0), 90.0, 0.01);
    EXPECT_NEAR(nav.calculateBearing(0.0, 0.0, 0.0, -1.0), 270.0, 0.01);
    EXPECT_NEAR(nav.calculateBearing(0.0, 0.0, -1.0, -1.0), 225.0, 0.5);
    EXPECT_NEAR(nav.calculateBearing(1.0, 0.0, 0.0, 0.0), 180.0, 0.01);
}

TEST(OperationsNavigationSystem, OutdatedCheck) {
    const NavigationSystem nav("3.0", Date(1, 1, 2026));

    EXPECT_FALSE(nav.isOutdated(Date(29, 1, 2026)));
    EXPECT_TRUE(nav.isOutdated(Date(30, 1, 2026)));
    EXPECT_FALSE(nav.isOutdated(Date(20, 12, 2025)));

    const NavigationSystem defaultNav;
    EXPECT_EQ(defaultNav.getVersion(), "1.0");
    EXPECT_EQ(defaultNav.getWaypointCount(), 0);
    EXPECT_EQ(defaultNav.getLastUpdate().toString(), "01.01.2026");
    EXPECT_FALSE(defaultNav.isOutdated(Date(1, 1, 2026)));
}
