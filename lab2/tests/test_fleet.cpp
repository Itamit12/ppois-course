/**
 * @file test_fleet.cpp
 * @brief Unit tests for the airline fleet domain (Fleet module).
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

#include <string>
#include <vector>

using namespace airline;

namespace {

AircraftType makeNarrowBodyType() {
    return AircraftType("Airbus", "A320", 180, 6000.0, 3.5);
}

Passenger makeFleetPassenger() {
    Passport passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian");
    ContactInfo contact("+7-900-123-45-67", "fleet@example.com", "+7-900-765-43-21");
    Person person("Ivan", "Petrov", Date(1, 1, 1990), passport, contact);
    return Passenger(person, 23.0);
}

struct FleetFixture {
    Address from{"A", "Moscow", "Russia", "1", 55.9726, 37.4146};
    Address to{"B", "Saint Petersburg", "Russia", "2", 59.8003, 30.2625};
    Airport origin{"SVO", "Sheremetyevo", "Moscow", from, true};
    Airport destination{"LED", "Pulkovo", "Saint Petersburg", to, true};
    FlightRoute route{&origin, &destination};
    AircraftType type{makeNarrowBodyType()};
    FuelTank tank{24000.0};
    Airliner airliner{"RA-73701", type, 2019, tank, {"Economy", "Business"}, "Wi-Fi"};
    Flight flight{"SU-100", &route, Date(15, 6, 2026), Date(15, 6, 2026),
                  "09:00", "10:30", &airliner, 7500.0};
};

} // namespace

TEST(FleetAircraftType, ConstructionAndGetters) {
    const AircraftType defaultType;
    EXPECT_EQ(defaultType.getManufacturer(), "");
    EXPECT_EQ(defaultType.getModel(), "");
    EXPECT_EQ(defaultType.getSeatCapacity(), 0);
    EXPECT_DOUBLE_EQ(defaultType.getMaxRange(), 0.0);
    EXPECT_DOUBLE_EQ(defaultType.getFuelBurnPerKm(), 0.0);

    const AircraftType type = makeNarrowBodyType();
    EXPECT_EQ(type.getManufacturer(), "Airbus");
    EXPECT_EQ(type.getModel(), "A320");
    EXPECT_EQ(type.getSeatCapacity(), 180);
    EXPECT_DOUBLE_EQ(type.getMaxRange(), 6000.0);
    EXPECT_DOUBLE_EQ(type.getFuelBurnPerKm(), 3.5);
}

TEST(FleetAircraftType, RangeFuelAndWideBody) {
    const AircraftType type = makeNarrowBodyType();
    EXPECT_TRUE(type.canReach(0.0));
    EXPECT_TRUE(type.canReach(6000.0));
    EXPECT_FALSE(type.canReach(6000.1));
    EXPECT_FALSE(type.canReach(-1.0));

    EXPECT_DOUBLE_EQ(type.estimateFuel(100.0), 350.0);
    EXPECT_DOUBLE_EQ(type.estimateFuel(0.0), 0.0);
    EXPECT_DOUBLE_EQ(type.estimateFuel(-10.0), 0.0);

    EXPECT_FALSE(type.isWideBody());
    const AircraftType boundary("Boeing", "757", 250, 7000.0, 4.0);
    EXPECT_FALSE(boundary.isWideBody());
    const AircraftType wide("Boeing", "777", 300, 15000.0, 8.0);
    EXPECT_TRUE(wide.isWideBody());
}

TEST(FleetAircraftType, Validation) {
    EXPECT_TRUE(makeNarrowBodyType().validate());
    EXPECT_FALSE(AircraftType().validate());
    EXPECT_FALSE(AircraftType("", "A320", 180, 6000.0, 3.5).validate());
    EXPECT_FALSE(AircraftType("Airbus", "", 180, 6000.0, 3.5).validate());
    EXPECT_FALSE(AircraftType("Airbus", "A320", 0, 6000.0, 3.5).validate());
    EXPECT_FALSE(AircraftType("Airbus", "A320", 180, 0.0, 3.5).validate());
    EXPECT_FALSE(AircraftType("Airbus", "A320", 180, 6000.0, 0.0).validate());
}

TEST(FleetFuelTank, ConstructionAndGetters) {
    const FuelTank empty;
    EXPECT_DOUBLE_EQ(empty.getCapacity(), 0.0);
    EXPECT_DOUBLE_EQ(empty.getLevel(), 0.0);
    EXPECT_FALSE(empty.isLow());
    EXPECT_DOUBLE_EQ(empty.percentage(), 0.0);

    const FuelTank full(1000.0);
    EXPECT_DOUBLE_EQ(full.getCapacity(), 1000.0);
    EXPECT_DOUBLE_EQ(full.getLevel(), 1000.0);
    EXPECT_FALSE(full.isLow());
    EXPECT_DOUBLE_EQ(full.percentage(), 100.0);

    const FuelTank clamped(-50.0);
    EXPECT_DOUBLE_EQ(clamped.getCapacity(), 0.0);
    EXPECT_DOUBLE_EQ(clamped.getLevel(), 0.0);
    EXPECT_FALSE(clamped.isLow());
    EXPECT_DOUBLE_EQ(clamped.percentage(), 0.0);
}

TEST(FleetFuelTank, RefuelConsumeAndLowLevel) {
    FuelTank tank(1000.0);
    EXPECT_DOUBLE_EQ(tank.consume(500.0), 500.0);
    EXPECT_DOUBLE_EQ(tank.getLevel(), 500.0);
    EXPECT_DOUBLE_EQ(tank.percentage(), 50.0);
    EXPECT_FALSE(tank.isLow());

    EXPECT_DOUBLE_EQ(tank.consume(300.0), 300.0);
    EXPECT_DOUBLE_EQ(tank.getLevel(), 200.0);
    EXPECT_FALSE(tank.isLow());
    EXPECT_DOUBLE_EQ(tank.consume(1.0), 1.0);
    EXPECT_TRUE(tank.isLow());

    EXPECT_DOUBLE_EQ(tank.consume(1000.0), 199.0);
    EXPECT_DOUBLE_EQ(tank.getLevel(), 0.0);
    tank.refuel(5000.0);
    EXPECT_DOUBLE_EQ(tank.getLevel(), 1000.0);
    EXPECT_DOUBLE_EQ(tank.percentage(), 100.0);
}

TEST(FleetFuelTank, NegativeAmountsThrow) {
    FuelTank tank(1000.0);
    EXPECT_THROW(tank.refuel(-1.0), AirlineException);
    EXPECT_THROW(tank.consume(-1.0), AirlineException);
    EXPECT_DOUBLE_EQ(tank.getLevel(), 1000.0);
}

TEST(FleetEngine, LifecycleAndHours) {
    const Engine defaultEngine;
    EXPECT_EQ(defaultEngine.getSerial(), "");
    EXPECT_DOUBLE_EQ(defaultEngine.getThrust(), 0.0);
    EXPECT_EQ(defaultEngine.getHours(), 0);
    EXPECT_EQ(defaultEngine.getStatus(), "Off");

    Engine engine("ENG-001", 120.0);
    EXPECT_EQ(engine.getSerial(), "ENG-001");
    EXPECT_DOUBLE_EQ(engine.getThrust(), 120.0);
    EXPECT_EQ(engine.getHours(), 0);
    EXPECT_EQ(engine.getStatus(), "Off");

    EXPECT_TRUE(engine.start());
    EXPECT_EQ(engine.getStatus(), "Running");
    EXPECT_FALSE(engine.start());
    engine.shutdown();
    EXPECT_EQ(engine.getStatus(), "Off");

    EXPECT_FALSE(engine.needsOverhaul());
    engine.addHours(19999);
    EXPECT_EQ(engine.getHours(), 19999);
    EXPECT_FALSE(engine.needsOverhaul());
    engine.addHours(1);
    EXPECT_TRUE(engine.needsOverhaul());
}

TEST(FleetEngine, NegativeHoursThrow) {
    Engine engine("ENG-002", 90.0);
    EXPECT_THROW(engine.addHours(-1), AirlineException);
    EXPECT_EQ(engine.getHours(), 0);
}

TEST(FleetAircraft, AssignmentAndMaintenance) {
    FleetFixture fixture;
    EXPECT_TRUE(fixture.airliner.isAvailable());
    EXPECT_EQ(fixture.airliner.getStatus(), "Available");

    fixture.airliner.assignToFlight(fixture.flight);
    EXPECT_FALSE(fixture.airliner.isAvailable());
    EXPECT_EQ(fixture.airliner.getStatus(), "InFlight");

    EXPECT_THROW(fixture.airliner.assignToFlight(fixture.flight), AircraftUnavailableException);
    EXPECT_THROW(fixture.airliner.sendToMaintenance(), AircraftUnavailableException);
}

TEST(FleetAircraft, FlightLinkValidation) {
    FleetFixture fixture;
    Flight unlinked;
    EXPECT_THROW(fixture.airliner.assignToFlight(unlinked), InvalidFlightException);
    EXPECT_TRUE(fixture.airliner.isAvailable());
}

TEST(FleetAircraft, FuelRangeAgeAndMaintenance) {
    FleetFixture fixture;
    EXPECT_DOUBLE_EQ(fixture.airliner.calculateFuel(100.0), 350.0);
    EXPECT_NEAR(fixture.airliner.currentRange(), 24000.0 / 3.5, 0.001);
    EXPECT_EQ(fixture.airliner.age(2026), 7);
    EXPECT_EQ(fixture.airliner.age(2010), 0);

    const AircraftType noBurn("Test", "Glider", 10, 1000.0, 0.0);
    FuelTank tank(100.0);
    Airliner glider("RA-00001", noBurn, 2020, tank, {"Economy"}, "None");
    EXPECT_DOUBLE_EQ(glider.currentRange(), 0.0);

    fixture.airliner.sendToMaintenance();
    EXPECT_EQ(fixture.airliner.getStatus(), "Maintenance");
    EXPECT_FALSE(fixture.airliner.isAvailable());
}

TEST(FleetAircraft, EnginesAndGetters) {
    FleetFixture fixture;
    fixture.airliner.addEngine(Engine("E1", 100.0));
    fixture.airliner.addEngine(Engine("E2", 150.5));
    EXPECT_EQ(fixture.airliner.getEngines().size(), 2u);
    EXPECT_DOUBLE_EQ(fixture.airliner.totalThrust(), 250.5);

    EXPECT_EQ(fixture.airliner.getRegistration(), "RA-73701");
    EXPECT_EQ(fixture.airliner.getType().getModel(), "A320");
    EXPECT_EQ(fixture.airliner.getYear(), 2019);
    EXPECT_EQ(fixture.airliner.getStatus(), "Available");
    EXPECT_DOUBLE_EQ(fixture.airliner.getFuelTank().getCapacity(), 24000.0);
}

TEST(FleetAirliner, CapacityAndBoarding) {
    FleetFixture fixture;
    EXPECT_EQ(fixture.airliner.totalSeats(), 180);
    EXPECT_EQ(fixture.airliner.availableSeats(20), 160);
    EXPECT_EQ(fixture.airliner.availableSeats(200), 0);
    EXPECT_EQ(fixture.airliner.availableSeats(-10), 190);
    EXPECT_TRUE(fixture.airliner.boardPassengers(180));
    EXPECT_TRUE(fixture.airliner.boardPassengers(0));
    EXPECT_THROW(fixture.airliner.boardPassengers(-1), InvalidPassengerDataException);
    EXPECT_THROW(fixture.airliner.boardPassengers(181), SeatUnavailableException);
    EXPECT_EQ(fixture.airliner.getCabinClasses().size(), 2u);
    EXPECT_EQ(fixture.airliner.getIfeSystem(), "Wi-Fi");
}

TEST(FleetAirliner, WifiDetection) {
    const AircraftType type = makeNarrowBodyType();
    FuelTank tank(1000.0);
    Airliner wifi("RA-1001", type, 2020, tank, {"Economy"}, "Wi-Fi");
    Airliner noneUpper("RA-1002", type, 2020, tank, {"Economy"}, "NONE");
    Airliner noneMixed("RA-1003", type, 2020, tank, {"Economy"}, "None");
    Airliner empty("RA-1004", type, 2020, tank, {"Economy"}, "");
    EXPECT_TRUE(wifi.hasWifi());
    EXPECT_FALSE(noneUpper.hasWifi());
    EXPECT_FALSE(noneMixed.hasWifi());
    EXPECT_FALSE(empty.hasWifi());
}

TEST(FleetAirliner, DefaultConstructionAndCategory) {
    Airliner defaultAirliner;
    EXPECT_EQ(defaultAirliner.totalSeats(), 0);
    EXPECT_EQ(defaultAirliner.availableSeats(10), 0);
    EXPECT_TRUE(defaultAirliner.getCabinClasses().empty());
    EXPECT_EQ(defaultAirliner.getIfeSystem(), "");
    EXPECT_FALSE(defaultAirliner.hasWifi());
    EXPECT_EQ(defaultAirliner.category(), "Airliner");
    EXPECT_TRUE(defaultAirliner.isAvailable());
}

TEST(FleetCargoPlane, LoadUnloadAndCapacity) {
    CargoPlane plane("RA-C001", makeNarrowBodyType(), 2020, FuelTank(5000.0), 10000.0, "Ramp");
    EXPECT_DOUBLE_EQ(plane.getCargoCapacity(), 10000.0);
    EXPECT_DOUBLE_EQ(plane.getLoadedCargo(), 0.0);
    EXPECT_EQ(plane.getLoadingSystem(), "Ramp");
    EXPECT_DOUBLE_EQ(plane.availableCapacity(), 10000.0);

    EXPECT_TRUE(plane.canCarry(10000.0));
    EXPECT_FALSE(plane.canCarry(10000.1));
    EXPECT_FALSE(plane.canCarry(0.0));
    EXPECT_FALSE(plane.canCarry(-1.0));

    EXPECT_TRUE(plane.loadCargo(4000.0));
    EXPECT_DOUBLE_EQ(plane.getLoadedCargo(), 4000.0);
    EXPECT_DOUBLE_EQ(plane.availableCapacity(), 6000.0);
    EXPECT_DOUBLE_EQ(plane.unloadCargo(1500.0), 2500.0);
    EXPECT_DOUBLE_EQ(plane.getLoadedCargo(), 2500.0);
    EXPECT_EQ(plane.category(), "CargoPlane");
    EXPECT_TRUE(plane.isAvailable());
}

TEST(FleetCargoPlane, InvalidCargoOperations) {
    CargoPlane plane("RA-C002", makeNarrowBodyType(), 2020, FuelTank(5000.0), 1000.0, "Ramp");
    EXPECT_THROW(plane.loadCargo(0.0), InvalidCargoException);
    EXPECT_THROW(plane.loadCargo(-5.0), InvalidCargoException);
    EXPECT_THROW(plane.loadCargo(1000.1), CargoCapacityExceededException);
    EXPECT_THROW(plane.unloadCargo(0.0), InvalidCargoException);
    EXPECT_THROW(plane.unloadCargo(1.0), InvalidCargoException);
    EXPECT_DOUBLE_EQ(plane.getLoadedCargo(), 0.0);

    CargoPlane defaultPlane;
    EXPECT_DOUBLE_EQ(defaultPlane.getCargoCapacity(), 0.0);
    EXPECT_EQ(defaultPlane.getLoadingSystem(), "");
    EXPECT_EQ(defaultPlane.category(), "CargoPlane");
    EXPECT_THROW(defaultPlane.unloadCargo(1.0), InvalidCargoException);
}

TEST(FleetPrivateJet, CharterAndLuxury) {
    Passenger passenger = makeFleetPassenger();
    PrivateJet charterJet("RA-J001", makeNarrowBodyType(), 2021, FuelTank(3000.0), "",
                          "Premium");
    EXPECT_TRUE(charterJet.isCharter());
    EXPECT_EQ(charterJet.getOwner(), "");
    EXPECT_EQ(charterJet.getInteriorStyle(), "Premium");
    EXPECT_EQ(charterJet.luxuryLevel(), "High");
    EXPECT_EQ(charterJet.category(), "PrivateJet");
    EXPECT_TRUE(charterJet.bookCharter(passenger));
    EXPECT_EQ(charterJet.getStatus(), "Chartered");
    EXPECT_FALSE(charterJet.isAvailable());

    PrivateJet namedCharter("RA-J002", makeNarrowBodyType(), 2021, FuelTank(3000.0),
                            "Charter", "Standard");
    EXPECT_TRUE(namedCharter.isCharter());
    EXPECT_EQ(namedCharter.luxuryLevel(), "Standard");
}

TEST(FleetPrivateJet, BookingRejections) {
    Passenger passenger = makeFleetPassenger();
    PrivateJet owned("RA-J003", makeNarrowBodyType(), 2021, FuelTank(3000.0),
                     "Owner LLC", "Premium");
    EXPECT_FALSE(owned.isCharter());
    EXPECT_THROW(owned.bookCharter(passenger), BookingException);
    EXPECT_TRUE(owned.isAvailable());

    PrivateJet busy("RA-J004", makeNarrowBodyType(), 2021, FuelTank(3000.0), "", "Premium");
    busy.sendToMaintenance();
    EXPECT_THROW(busy.bookCharter(passenger), AircraftUnavailableException);
}

TEST(FleetPrivateJet, DefaultConstruction) {
    PrivateJet defaultJet;
    EXPECT_TRUE(defaultJet.isCharter());
    EXPECT_EQ(defaultJet.getOwner(), "");
    EXPECT_EQ(defaultJet.getInteriorStyle(), "");
    EXPECT_EQ(defaultJet.luxuryLevel(), "Standard");
    EXPECT_EQ(defaultJet.category(), "PrivateJet");
    EXPECT_TRUE(defaultJet.isAvailable());
}

TEST(FleetHangar, ParkingReleaseAndOccupancy) {
    const Hangar emptyHangar;
    EXPECT_EQ(emptyHangar.getNumber(), 0);
    EXPECT_EQ(emptyHangar.getCapacity(), 0);
    EXPECT_FALSE(emptyHangar.hasSpace());
    EXPECT_DOUBLE_EQ(emptyHangar.occupancy(), 0.0);
    EXPECT_TRUE(emptyHangar.getAircraft().empty());

    const Hangar clamped(-1, -5);
    EXPECT_EQ(clamped.getNumber(), -1);
    EXPECT_EQ(clamped.getCapacity(), 0);
    EXPECT_FALSE(clamped.hasSpace());
    EXPECT_DOUBLE_EQ(clamped.occupancy(), 0.0);

    Hangar hangar(7, 2);
    FleetFixture fixture;
    EXPECT_EQ(hangar.getNumber(), 7);
    EXPECT_EQ(hangar.getCapacity(), 2);
    EXPECT_TRUE(hangar.park(&fixture.airliner));
    EXPECT_EQ(hangar.getAircraft().size(), 1u);
    EXPECT_DOUBLE_EQ(hangar.occupancy(), 50.0);
    EXPECT_TRUE(hangar.hasSpace());
    EXPECT_TRUE(hangar.release("RA-73701"));
    EXPECT_FALSE(hangar.release("RA-73701"));
    EXPECT_TRUE(hangar.getAircraft().empty());
}

TEST(FleetHangar, NullAndFullRejections) {
    Hangar hangar(1, 1);
    EXPECT_THROW(hangar.park(nullptr), AircraftUnavailableException);

    FleetFixture fixture;
    EXPECT_TRUE(hangar.park(&fixture.airliner));
    EXPECT_FALSE(hangar.hasSpace());
    EXPECT_DOUBLE_EQ(hangar.occupancy(), 100.0);
    EXPECT_THROW(hangar.park(&fixture.airliner), AircraftUnavailableException);
}
