/**
 * @file Airline.h
 * @brief Object model of an airline company (lab 2 domain: "Airline").
 *
 * The header contains declarations of 60 domain classes grouped by module:
 * common value objects, people, fleet, operations, commerce, services and
 * management. Implementations live in src/*.cpp.
 *
 * @author Itamit
 * @date 2026
 */

#ifndef AIRLINE_AIRLINE_H
#define AIRLINE_AIRLINE_H

#include "Exceptions.h"

#include <string>
#include <vector>

namespace airline {

// Forward declarations keep the header free of circular includes.
class Aircraft;
class AircraftType;
class Airport;
class BoardingPass;
class Booking;
class Cargo;
class CargoPlane;
class CateringOrder;
class CheckInDesk;
class Crew;
class CrewAssignment;
class CrewRoster;
class CustomerFeedback;
class Department;
class Dispatcher;
class EmergencyProcedure;
class Employee;
class Engine;
class Fare;
class Flight;
class FlightAttendant;
class FlightLog;
class FlightPlan;
class FlightRoute;
class FlightSchedule;
class FuelTank;
class Gate;
class Hangar;
class Hub;
class IncidentReport;
class Invoice;
class LoyaltyAccount;
class LoyaltyProgram;
class MaintenanceRecord;
class MaintenanceSchedule;
class Mechanic;
class Meal;
class NavigationSystem;
class Passenger;
class Payment;
class Pilot;
class PricingEngine;
class PrivateJet;
class RefundPolicy;
class RevenueReport;
class Runway;
class Seat;
class Terminal;
class Ticket;
class Visa;
class WeatherReport;

// =====================================================================
// Common value objects
// =====================================================================

/** @brief Calendar date (day, month, year). */
class Date {
public:
    Date();
    Date(int day, int month, int year);

    bool isValid() const;
    std::string toString() const;
    Date addDays(int days) const;
    int daysBetween(const Date& other) const;
    bool isBefore(const Date& other) const;
    bool isSameDay(const Date& other) const;
    bool isWeekend() const;

    int getDay() const { return day_; }
    int getMonth() const { return month_; }
    int getYear() const { return year_; }

private:
    int day_;
    int month_;
    int year_;
};

/** @brief Postal address with geographic coordinates. */
class Address {
public:
    Address();
    Address(std::string street, std::string city, std::string country,
            std::string postalCode, double latitude, double longitude);

    std::string format() const;
    double distanceTo(const Address& other) const;
    bool isValid() const;
    bool isSameCountry(const Address& other) const;

    std::string getStreet() const { return street_; }
    std::string getCity() const { return city_; }
    std::string getCountry() const { return country_; }
    double getLatitude() const { return latitude_; }
    double getLongitude() const { return longitude_; }

private:
    std::string street_;
    std::string city_;
    std::string country_;
    std::string postalCode_;
    double latitude_;
    double longitude_;
};

/** @brief Phone and e-mail contact details. */
class ContactInfo {
public:
    ContactInfo();
    ContactInfo(std::string phone, std::string email, std::string emergencyPhone);

    bool isValidEmail() const;
    std::string maskedPhone() const;
    bool updateEmail(const std::string& email);
    bool updatePhone(const std::string& phone);

    std::string getPhone() const { return phone_; }
    std::string getEmail() const { return email_; }
    std::string getEmergencyPhone() const { return emergencyPhone_; }

private:
    std::string phone_;
    std::string email_;
    std::string emergencyPhone_;
};

/** @brief Foreign passport of a person. */
class Passport {
public:
    Passport();
    Passport(std::string number, std::string issuedBy, Date issueDate,
             Date expiryDate, std::string nationality);

    bool isValidOn(const Date& date) const;
    bool isExpired(const Date& date) const;
    std::string maskedNumber() const;

    std::string getNumber() const { return number_; }
    std::string getNationality() const { return nationality_; }
    Date getExpiryDate() const { return expiryDate_; }

private:
    std::string number_;
    std::string issuedBy_;
    Date issueDate_;
    Date expiryDate_;
    std::string nationality_;
};

/** @brief Entry visa for a specific country. */
class Visa {
public:
    Visa();
    Visa(std::string country, std::string number, Date validFrom, Date validUntil);

    bool isValidFor(const std::string& country, const Date& date) const;
    void extend(int days);
    bool isExpired(const Date& date) const;

    std::string getCountry() const { return country_; }
    std::string getNumber() const { return number_; }

private:
    std::string country_;
    std::string number_;
    Date validFrom_;
    Date validUntil_;
};

/** @brief Monetary amount in a fixed currency. */
class Money {
public:
    Money();
    Money(double amount, std::string currency);

    Money add(const Money& other) const;
    Money subtract(const Money& other) const;
    Money convertTo(double rate, const std::string& currency) const;
    bool isPositive() const;
    std::string format() const;

    double getAmount() const { return amount_; }
    std::string getCurrency() const { return currency_; }

private:
    double amount_;
    std::string currency_;
};

/** @brief Base class for every human in the domain. */
class Person {
public:
    Person();
    Person(std::string firstName, std::string lastName, Date birthDate,
           Passport passport, ContactInfo contact);
    virtual ~Person() = default;

    std::string fullName() const;
    int age(const Date& today) const;
    bool isAdult(const Date& today) const;
    void updateContact(const ContactInfo& contact);
    bool hasValidPassport(const Date& date) const;

    std::string getFirstName() const { return firstName_; }
    std::string getLastName() const { return lastName_; }
    Date getBirthDate() const { return birthDate_; }
    Passport getPassport() const { return passport_; }
    ContactInfo getContact() const { return contact_; }

private:
    std::string firstName_;
    std::string lastName_;
    Date birthDate_;
    Passport passport_;
    ContactInfo contact_;
};

// =====================================================================
// People and crews
// =====================================================================

/** @brief Employee of the airline. */
class Employee : public Person {
public:
    Employee();
    Employee(const Person& person, std::string employeeId, Date hireDate,
             double salary, std::string department);

    void promote(double raise);
    double calculateBonus(double percent) const;
    void terminate();
    bool isActive() const;
    int yearsOfService(const Date& today) const;

    std::string getEmployeeId() const { return employeeId_; }
    Date getHireDate() const { return hireDate_; }
    double getSalary() const { return salary_; }
    std::string getDepartment() const { return department_; }
    std::string getStatus() const { return status_; }

private:
    std::string employeeId_;
    Date hireDate_;
    double salary_;
    std::string department_;
    std::string status_;
};

/** @brief Pilot with type ratings and flight hours. */
class Pilot : public Employee {
public:
    Pilot();
    Pilot(const Employee& base, std::string licenseNumber, int flightHours,
          std::string rank);

    bool canFly(const AircraftType& type) const;
    void addTypeRating(const std::string& typeRating);
    void addFlightHours(int hours);
    void upgradeRank();
    bool isCaptain() const;
    bool renewLicense(const Date& date);

    std::string getLicenseNumber() const { return licenseNumber_; }
    int getFlightHours() const { return flightHours_; }
    std::string getRank() const { return rank_; }

private:
    std::string licenseNumber_;
    int flightHours_;
    std::string rank_;
    std::vector<std::string> typeRatings_;
};

/** @brief Cabin crew member. */
class FlightAttendant : public Employee {
public:
    FlightAttendant();
    FlightAttendant(const Employee& base, std::string rank);

    void addLanguage(const std::string& language);
    bool canSpeak(const std::string& language) const;
    bool assignToCabin(int cabinNumber);
    bool isSenior() const;

    std::string getRank() const { return rank_; }
    std::vector<std::string> getLanguages() const { return languages_; }

private:
    std::vector<std::string> languages_;
    std::string rank_;
    std::vector<std::string> certifications_;
};

/** @brief Aircraft maintenance technician. */
class Mechanic : public Employee {
public:
    Mechanic();
    Mechanic(const Employee& base, std::string specialization);

    void certify(const std::string& certificate);
    bool canService(const AircraftType& type) const;
    bool inspect(const Aircraft& aircraft) const;

    std::string getSpecialization() const { return specialization_; }

private:
    std::string specialization_;
    std::vector<std::string> certificates_;
};

/** @brief Flight dispatcher who releases flights. */
class Dispatcher : public Employee {
public:
    Dispatcher();
    Dispatcher(const Employee& base, std::string shift, std::string radioCallsign);

    bool assignFlight(Flight& flight, Crew& crew);
    void releaseFlight(Flight& flight);
    void handleEmergency(const IncidentReport& report);
    bool isOnShift(const std::string& shift) const;

    std::string getShift() const { return shift_; }
    std::string getRadioCallsign() const { return radioCallsign_; }

private:
    std::string shift_;
    std::string radioCallsign_;
};

/** @brief Airline customer. */
class Passenger : public Person {
public:
    Passenger();
    Passenger(const Person& person, double baggageAllowance);

    void addMiles(int miles);
    bool redeemMiles(int miles);
    bool upgradeClass(Ticket& ticket);
    bool hasValidDocuments(const Date& date) const;
    void requestSpecialAssistance(const std::string& note);
    void linkLoyaltyAccount(LoyaltyAccount* account);

    double getBaggageAllowance() const { return baggageAllowance_; }
    std::string getPreferences() const { return preferences_; }
    LoyaltyAccount* getLoyaltyAccount() const { return loyaltyAccount_; }

private:
    LoyaltyAccount* loyaltyAccount_;
    std::string preferences_;
    double baggageAllowance_;
};

/** @brief Flight crew (captain plus members). */
class Crew {
public:
    Crew();
    explicit Crew(int minSize);

    void addMember(Employee* member);
    bool removeMember(const std::string& employeeId);
    bool isComplete() const;
    int totalFlightHours() const;
    Employee* findMember(const std::string& employeeId) const;
    void setCaptain(Pilot* captain);

    int getMinSize() const { return minSize_; }
    Pilot* getCaptain() const { return captain_; }
    std::vector<Employee*> getMembers() const { return members_; }

private:
    std::vector<Employee*> members_;
    Pilot* captain_;
    int minSize_;
};

/** @brief Assignment of a crew to a concrete flight. */
class CrewAssignment {
public:
    CrewAssignment();
    CrewAssignment(Crew* crew, Flight* flight, std::string role, Date assignedAt);

    bool confirm();
    void release();
    bool isActive() const;

    Crew* getCrew() const { return crew_; }
    Flight* getFlight() const { return flight_; }
    std::string getRole() const { return role_; }

private:
    Crew* crew_;
    Flight* flight_;
    std::string role_;
    Date assignedAt_;
    bool active_;
};

// =====================================================================
// Fleet
// =====================================================================

/** @brief Technical characteristics of an aircraft model. */
class AircraftType {
public:
    AircraftType();
    AircraftType(std::string manufacturer, std::string model, int seatCapacity,
                 double maxRange, double fuelBurnPerKm);

    bool canReach(double distance) const;
    double estimateFuel(double distance) const;
    bool isWideBody() const;
    bool validate() const;

    std::string getManufacturer() const { return manufacturer_; }
    std::string getModel() const { return model_; }
    int getSeatCapacity() const { return seatCapacity_; }
    double getMaxRange() const { return maxRange_; }
    double getFuelBurnPerKm() const { return fuelBurnPerKm_; }

private:
    std::string manufacturer_;
    std::string model_;
    int seatCapacity_;
    double maxRange_;
    double fuelBurnPerKm_;
};

/** @brief Fuel tank of an aircraft. */
class FuelTank {
public:
    FuelTank();
    explicit FuelTank(double capacity);

    void refuel(double liters);
    double consume(double liters);
    bool isLow() const;
    double percentage() const;

    double getCapacity() const { return capacity_; }
    double getLevel() const { return level_; }

private:
    double capacity_;
    double level_;
};

/** @brief Jet engine installed on an aircraft. */
class Engine {
public:
    Engine();
    Engine(std::string serial, double thrust);

    bool start();
    void shutdown();
    bool needsOverhaul() const;
    void addHours(int hours);

    std::string getSerial() const { return serial_; }
    double getThrust() const { return thrust_; }
    int getHours() const { return hours_; }
    std::string getStatus() const { return status_; }

private:
    std::string serial_;
    double thrust_;
    int hours_;
    std::string status_;
};

/** @brief Abstract aircraft. */
class Aircraft {
public:
    virtual ~Aircraft() = default;

    bool isAvailable() const;
    double calculateFuel(double distance) const;
    void assignToFlight(Flight& flight);
    void sendToMaintenance();
    int age(int currentYear) const;
    double currentRange() const;
    void addEngine(const Engine& engine);
    double totalThrust() const;
    virtual std::string category() const = 0;

    std::string getRegistration() const { return registration_; }
    AircraftType getType() const { return type_; }
    int getYear() const { return year_; }
    std::string getStatus() const { return status_; }
    FuelTank getFuelTank() const { return fuelTank_; }
    std::vector<Engine> getEngines() const { return engines_; }

protected:
    Aircraft();
    Aircraft(std::string registration, AircraftType type, int year, FuelTank tank);

    std::string registration_;
    AircraftType type_;
    int year_;
    std::string status_;
    FuelTank fuelTank_;
    std::vector<Engine> engines_;
};

/** @brief Passenger aircraft with cabins and IFE. */
class Airliner : public Aircraft {
public:
    Airliner();
    Airliner(std::string registration, AircraftType type, int year, FuelTank tank,
             std::vector<std::string> cabinClasses, std::string ifeSystem);

    bool boardPassengers(int count);
    int totalSeats() const;
    int availableSeats(int booked) const;
    bool hasWifi() const;
    std::string category() const override;

    std::vector<std::string> getCabinClasses() const { return cabinClasses_; }
    std::string getIfeSystem() const { return ifeSystem_; }

private:
    std::vector<std::string> cabinClasses_;
    std::string ifeSystem_;
};

/** @brief Freighter aircraft. */
class CargoPlane : public Aircraft {
public:
    CargoPlane();
    CargoPlane(std::string registration, AircraftType type, int year, FuelTank tank,
               double cargoCapacity, std::string loadingSystem);

    bool loadCargo(double weight);
    double unloadCargo(double weight);
    double availableCapacity() const;
    bool canCarry(double weight) const;
    std::string category() const override;

    double getCargoCapacity() const { return cargoCapacity_; }
    double getLoadedCargo() const { return loadedCargo_; }
    std::string getLoadingSystem() const { return loadingSystem_; }

private:
    double cargoCapacity_;
    std::string loadingSystem_;
    double loadedCargo_;
};

/** @brief Business jet available for charter. */
class PrivateJet : public Aircraft {
public:
    PrivateJet();
    PrivateJet(std::string registration, AircraftType type, int year, FuelTank tank,
               std::string owner, std::string interiorStyle);

    bool isCharter() const;
    bool bookCharter(const Passenger& passenger);
    std::string luxuryLevel() const;
    std::string category() const override;

    std::string getOwner() const { return owner_; }
    std::string getInteriorStyle() const { return interiorStyle_; }

private:
    std::string owner_;
    std::string interiorStyle_;
};

/** @brief Hangar for parking aircraft. */
class Hangar {
public:
    Hangar();
    Hangar(int number, int capacity);

    bool park(Aircraft* aircraft);
    bool release(const std::string& registration);
    bool hasSpace() const;
    double occupancy() const;

    int getNumber() const { return number_; }
    int getCapacity() const { return capacity_; }
    std::vector<Aircraft*> getAircraft() const { return aircraft_; }

private:
    int number_;
    int capacity_;
    std::vector<Aircraft*> aircraft_;
};

// =====================================================================
// Operations
// =====================================================================

/** @brief Airport with an IATA code and address. */
class Airport {
public:
    Airport();
    Airport(std::string code, std::string name, std::string city,
            Address address, bool international);

    bool isInternational() const;
    double distanceTo(const Airport& other) const;
    bool validateCode() const;
    std::string localName() const;

    std::string getCode() const { return code_; }
    std::string getName() const { return name_; }
    std::string getCity() const { return city_; }
    Address getAddress() const { return address_; }

private:
    std::string code_;
    std::string name_;
    std::string city_;
    Address address_;
    bool international_;
};

/** @brief Route between two airports. */
class FlightRoute {
public:
    FlightRoute();
    FlightRoute(Airport* origin, Airport* destination);

    double calculateDistance() const;
    double estimateDuration(double speedKmH) const;
    void addWaypoint(const std::string& waypoint);
    bool isDirect() const;

    Airport* getOrigin() const { return origin_; }
    Airport* getDestination() const { return destination_; }
    double getDistance() const { return distance_; }
    std::vector<std::string> getWaypoints() const { return waypoints_; }

private:
    Airport* origin_;
    Airport* destination_;
    double distance_;
    std::vector<std::string> waypoints_;
};

/** @brief Scheduled flight. */
class Flight {
public:
    Flight();
    Flight(std::string number, FlightRoute* route, Date departureDate,
           Date arrivalDate, std::string departureTime, std::string arrivalTime,
           Aircraft* aircraft, double basePrice);

    int durationMinutes() const;
    int availableSeats() const;
    void delay(int minutes);
    void cancel();
    bool boardPassenger(Passenger& passenger);
    double loadFactor() const;
    bool isDelayed() const;
    double priceWithTax(double taxRate) const;
    void setStatus(const std::string& status);

    std::string getNumber() const { return number_; }
    FlightRoute* getRoute() const { return route_; }
    Date getDepartureDate() const { return departureDate_; }
    Date getArrivalDate() const { return arrivalDate_; }
    std::string getDepartureTime() const { return departureTime_; }
    std::string getArrivalTime() const { return arrivalTime_; }
    Aircraft* getAircraft() const { return aircraft_; }
    std::string getStatus() const { return status_; }
    double getBasePrice() const { return basePrice_; }
    int getBookedSeats() const { return bookedSeats_; }
    int getDelayMinutes() const { return delayMinutes_; }

private:
    std::string number_;
    FlightRoute* route_;
    Date departureDate_;
    Date arrivalDate_;
    std::string departureTime_;
    std::string arrivalTime_;
    Aircraft* aircraft_;
    std::string status_;
    double basePrice_;
    int bookedSeats_;
    int delayMinutes_;
};

/** @brief Collection of flights for a season. */
class FlightSchedule {
public:
    FlightSchedule();
    explicit FlightSchedule(std::string season);

    void addFlight(Flight* flight);
    bool removeFlight(const std::string& number);
    std::vector<Flight*> findFlights(const std::string& originCode,
                                     const std::string& destinationCode) const;
    bool hasConflict(const Flight& flight) const;
    std::vector<Flight*> flightsOn(const Date& date) const;

    std::string getSeason() const { return season_; }
    std::vector<Flight*> getFlights() const { return flights_; }

private:
    std::vector<Flight*> flights_;
    std::string season_;
};

/** @brief Pre-flight plan with fuel and altitude. */
class FlightPlan {
public:
    FlightPlan();
    FlightPlan(Flight* flight, FlightRoute* route, double cruiseAltitude);

    double calculateFuel();
    bool approve();
    void reject();
    bool isValid() const;

    Flight* getFlight() const { return flight_; }
    FlightRoute* getRoute() const { return route_; }
    double getFuelRequired() const { return fuelRequired_; }
    double getCruiseAltitude() const { return cruiseAltitude_; }
    bool isApproved() const { return approved_; }

private:
    Flight* flight_;
    FlightRoute* route_;
    double cruiseAltitude_;
    double fuelRequired_;
    bool approved_;
};

/** @brief Airport runway. */
class Runway {
public:
    Runway();
    Runway(std::string code, double length, double width, std::string surface);

    bool canLand(const Aircraft& aircraft) const;
    bool occupy();
    void release();
    bool isSuitable(const Aircraft& aircraft) const;

    std::string getCode() const { return code_; }
    double getLength() const { return length_; }
    double getWidth() const { return width_; }
    std::string getSurface() const { return surface_; }
    bool isAvailable() const { return available_; }

private:
    std::string code_;
    double length_;
    double width_;
    std::string surface_;
    bool available_;
};

/** @brief Boarding gate. */
class Gate {
public:
    Gate();
    Gate(std::string number, Terminal* terminal);

    bool assignFlight(Flight* flight);
    void release();
    bool isOccupied() const;
    bool supportsWideBody() const;

    std::string getNumber() const { return number_; }
    Terminal* getTerminal() const { return terminal_; }
    Flight* getFlight() const { return flight_; }
    bool isAvailable() const { return available_; }

private:
    std::string number_;
    Terminal* terminal_;
    bool available_;
    Flight* flight_;
};

/** @brief Airport terminal with gates. */
class Terminal {
public:
    Terminal();
    Terminal(std::string name, int capacity);

    void addGate(Gate* gate);
    Gate* findFreeGate() const;
    int totalCapacity() const;
    bool isFull() const;

    std::string getName() const { return name_; }
    int getCapacity() const { return capacity_; }
    std::vector<Gate*> getGates() const { return gates_; }

private:
    std::string name_;
    std::vector<Gate*> gates_;
    int capacity_;
};

/** @brief Weather conditions for departure and landing. */
class WeatherReport {
public:
    WeatherReport();
    WeatherReport(std::string condition, double windSpeed, double visibility,
                  double temperature, Date timestamp);

    bool isSafeForLanding() const;
    bool isSafeForTakeoff() const;
    int severity() const;
    std::string describe() const;

    std::string getCondition() const { return condition_; }
    double getWindSpeed() const { return windSpeed_; }
    double getVisibility() const { return visibility_; }
    double getTemperature() const { return temperature_; }
    Date getTimestamp() const { return timestamp_; }

private:
    std::string condition_;
    double windSpeed_;
    double visibility_;
    double temperature_;
    Date timestamp_;
};

/** @brief On-board navigation equipment. */
class NavigationSystem {
public:
    NavigationSystem();
    NavigationSystem(std::string version, Date lastUpdate);

    void addWaypoint(int count);
    double calculateBearing(double lat1, double lon1, double lat2, double lon2) const;
    bool isOutdated(const Date& today) const;

    std::string getVersion() const { return version_; }
    Date getLastUpdate() const { return lastUpdate_; }
    int getWaypointCount() const { return waypointCount_; }

private:
    std::string version_;
    Date lastUpdate_;
    int waypointCount_;
};

// =====================================================================
// Commerce
// =====================================================================

/** @brief Seat inside an aircraft cabin. */
class Seat {
public:
    Seat();
    Seat(std::string number, int row, char letter, std::string travelClass,
         bool extraLegroom);

    void reserve();
    void release();
    bool isWindow() const;
    double priceMultiplier() const;

    std::string getNumber() const { return number_; }
    int getRow() const { return row_; }
    char getLetter() const { return letter_; }
    std::string getTravelClass() const { return travelClass_; }
    bool isAvailable() const { return available_; }
    bool hasExtraLegroom() const { return extraLegroom_; }

private:
    std::string number_;
    int row_;
    char letter_;
    std::string travelClass_;
    bool available_;
    bool extraLegroom_;
};

/** @brief Ticket for one flight segment. */
class Ticket {
public:
    Ticket();
    Ticket(Passenger* passenger, Flight* flight, Seat* seat,
           std::string travelClass, Money price);

    bool checkIn();
    void cancel();
    Money refund();
    bool changeSeat(Seat* newSeat);
    Money calculateRefund(double feePercent) const;
    bool isRefundable() const;
    void upgradeClass();

    Passenger* getPassenger() const { return passenger_; }
    Flight* getFlight() const { return flight_; }
    Seat* getSeat() const { return seat_; }
    std::string getTravelClass() const { return travelClass_; }
    Money getPrice() const { return price_; }
    std::string getStatus() const { return status_; }

private:
    Passenger* passenger_;
    Flight* flight_;
    Seat* seat_;
    std::string travelClass_;
    Money price_;
    std::string status_;
};

/** @brief Booking that groups several flight segments. */
class Booking {
public:
    Booking();
    Booking(Passenger* passenger, Date createdAt);

    void addSegment(Ticket* ticket);
    void confirm();
    void cancel();
    Money totalPrice() const;
    int segmentCount() const;

    Passenger* getPassenger() const { return passenger_; }
    std::string getStatus() const { return status_; }
    std::vector<Ticket*> getTickets() const { return tickets_; }

private:
    Passenger* passenger_;
    std::vector<Ticket*> tickets_;
    std::string status_;
    Date createdAt_;
};

/** @brief Boarding pass issued after check-in. */
class BoardingPass {
public:
    BoardingPass();
    BoardingPass(Ticket* ticket, Gate* gate, std::string boardingTime);

    bool generate();
    bool validate() const;
    std::string format() const;
    bool isBoardingNow(const std::string& currentTime) const;

    Ticket* getTicket() const { return ticket_; }
    Gate* getGate() const { return gate_; }
    std::string getBoardingTime() const { return boardingTime_; }
    int getSequence() const { return sequence_; }

private:
    Ticket* ticket_;
    Gate* gate_;
    std::string boardingTime_;
    int sequence_;
};

/** @brief Fare rules for a ticket. */
class Fare {
public:
    Fare();
    Fare(std::string name, Money basePrice, double baggageAllowance,
         bool refundable, Money changeFee);

    Money calculateFor(const Flight& flight) const;
    bool isRefundable() const;
    Money changeCost() const;
    std::string describe() const;

    std::string getName() const { return name_; }
    Money getBasePrice() const { return basePrice_; }
    double getBaggageAllowance() const { return baggageAllowance_; }

private:
    std::string name_;
    Money basePrice_;
    double baggageAllowance_;
    bool refundable_;
    Money changeFee_;
};

/** @brief Payment transaction. */
class Payment {
public:
    Payment();
    Payment(Money amount, std::string method, Date date);

    bool process();
    void refund();
    bool isSuccessful() const;
    void fail(const std::string& reason);

    Money getAmount() const { return amount_; }
    std::string getMethod() const { return method_; }
    std::string getStatus() const { return status_; }
    std::string getTransactionId() const { return transactionId_; }
    std::string getReason() const { return reason_; }
    Date getDate() const { return date_; }

private:
    Money amount_;
    std::string method_;
    std::string status_;
    Date date_;
    std::string transactionId_;
    std::string reason_;
};

/** @brief Invoice with line items and tax. */
class Invoice {
public:
    Invoice();
    Invoice(std::string number, Payment* payment, double taxRate);

    void addItem(const Money& item);
    Money subtotal() const;
    Money total() const;
    bool isPaid() const;

    std::string getNumber() const { return number_; }
    double getTaxRate() const { return taxRate_; }
    std::vector<Money> getItems() const { return items_; }

private:
    std::string number_;
    Payment* payment_;
    std::vector<Money> items_;
    double taxRate_;
};

/** @brief Refund rules applied to a ticket. */
class RefundPolicy {
public:
    RefundPolicy();
    RefundPolicy(bool refundable, double feePercent, int daysBefore);

    Money calculateRefund(const Money& amount) const;
    bool isEligible(const Ticket& ticket) const;
    std::string describe() const;

    bool isRefundable() const { return refundable_; }
    double getFeePercent() const { return feePercent_; }
    int getDaysBefore() const { return daysBefore_; }

private:
    bool refundable_;
    double feePercent_;
    int daysBefore_;
};

/** @brief Calculates ticket prices from demand and fuel price. */
class PricingEngine {
public:
    PricingEngine();
    PricingEngine(double demandFactor, double fuelPrice, double taxes);

    Money calculateTicketPrice(const Flight& flight, const Fare& fare) const;
    Money applyDiscount(const Money& price, double percent) const;
    double seasonalMultiplier(int month) const;

    double getDemandFactor() const { return demandFactor_; }
    double getFuelPrice() const { return fuelPrice_; }
    double getTaxes() const { return taxes_; }

private:
    double demandFactor_;
    double fuelPrice_;
    double taxes_;
};

/** @brief Airline loyalty program. */
class LoyaltyProgram {
public:
    LoyaltyProgram();
    LoyaltyProgram(std::string name, std::vector<std::string> tiers,
                   double milesPerDollar);

    int accrueMiles(double amount) const;
    Money redeemMiles(int miles) const;
    std::string tierFor(int miles) const;
    double calculateDiscount(int miles) const;

    std::string getName() const { return name_; }
    std::vector<std::string> getTiers() const { return tiers_; }
    double getMilesPerDollar() const { return milesPerDollar_; }

private:
    std::string name_;
    std::vector<std::string> tiers_;
    double milesPerDollar_;
};

/** @brief Personal loyalty account of a passenger. */
class LoyaltyAccount {
public:
    LoyaltyAccount();
    LoyaltyAccount(Passenger* passenger, Date joinDate);

    void addMiles(int miles);
    bool redeemMiles(int miles);
    void upgradeTier();
    bool isElite() const;

    Passenger* getPassenger() const { return passenger_; }
    int getMiles() const { return miles_; }
    std::string getTier() const { return tier_; }
    Date getJoinDate() const { return joinDate_; }

private:
    Passenger* passenger_;
    int miles_;
    std::string tier_;
    Date joinDate_;
};

// =====================================================================
// Services
// =====================================================================

/** @brief Checked baggage item. */
class Baggage {
public:
    Baggage();
    Baggage(std::string tag, double weight, std::string dimensions,
            Passenger* passenger);

    bool checkWeight(double limit) const;
    bool isOverweight(double limit) const;
    Money calculateFee(double limit, double ratePerKg) const;
    void track(const std::string& status);

    std::string getTag() const { return tag_; }
    double getWeight() const { return weight_; }
    std::string getDimensions() const { return dimensions_; }
    Passenger* getPassenger() const { return passenger_; }
    std::string getStatus() const { return status_; }

private:
    std::string tag_;
    double weight_;
    std::string dimensions_;
    Passenger* passenger_;
    std::string status_;
};

/** @brief Air cargo shipment. */
class Cargo {
public:
    Cargo();
    Cargo(std::string id, double weight, double volume, std::string type,
          bool dangerous);

    Money calculateCost(double ratePerKg) const;
    bool isDangerous() const;
    bool validate() const;
    std::string describe() const;

    std::string getId() const { return id_; }
    double getWeight() const { return weight_; }
    double getVolume() const { return volume_; }
    std::string getType() const { return type_; }

private:
    std::string id_;
    double weight_;
    double volume_;
    std::string type_;
    bool dangerous_;
};

/** @brief Meal served on board. */
class Meal {
public:
    Meal();
    Meal(std::string type, Money price, int calories, bool vegetarian);

    bool isVegetarian() const;
    std::string describe() const;
    Money priceWithTax(double taxRate) const;

    std::string getType() const { return type_; }
    Money getPrice() const { return price_; }
    int getCalories() const { return calories_; }

private:
    std::string type_;
    Money price_;
    int calories_;
    bool vegetarian_;
};

/** @brief Catering order for a flight. */
class CateringOrder {
public:
    CateringOrder();
    explicit CateringOrder(Flight* flight);

    void addMeal(const Meal& meal);
    int totalCalories() const;
    void markDelivered();
    Money cost() const;

    Flight* getFlight() const { return flight_; }
    std::vector<Meal> getMeals() const { return meals_; }
    bool isDelivered() const { return delivered_; }

private:
    Flight* flight_;
    std::vector<Meal> meals_;
    bool delivered_;
};

/** @brief Check-in counter at a terminal. */
class CheckInDesk {
public:
    CheckInDesk();
    CheckInDesk(int number, Terminal* terminal);

    void open();
    void close();
    bool servePassenger();
    int queueLength() const;
    void addToQueue(int count);

    int getNumber() const { return number_; }
    Terminal* getTerminal() const { return terminal_; }
    bool isOpen() const { return open_; }
    int getQueue() const { return queue_; }

private:
    int number_;
    Terminal* terminal_;
    bool open_;
    int queue_;
};

/** @brief Customer feedback about a flight. */
class CustomerFeedback {
public:
    CustomerFeedback();
    CustomerFeedback(Passenger* passenger, int rating, std::string comment);

    bool isPositive() const;
    bool escalate();
    std::string summary() const;

    Passenger* getPassenger() const { return passenger_; }
    int getRating() const { return rating_; }
    std::string getComment() const { return comment_; }

private:
    Passenger* passenger_;
    int rating_;
    std::string comment_;
};

// =====================================================================
// Management
// =====================================================================

/** @brief Structural department of the airline. */
class Department {
public:
    Department();
    Department(std::string name, double budget);

    void addEmployee(Employee* employee);
    double totalSalary() const;
    bool isOverBudget() const;
    Employee* findEmployee(const std::string& id) const;

    std::string getName() const { return name_; }
    double getBudget() const { return budget_; }
    std::vector<Employee*> getEmployees() const { return employees_; }

private:
    std::string name_;
    std::vector<Employee*> employees_;
    double budget_;
};

/** @brief Hub airport and its share in the route network. */
class Hub {
public:
    Hub();
    Hub(Airport* airport, double share, int dailyFlights);

    void increaseShare(double delta);
    bool isPrimary() const;
    std::string describe() const;

    Airport* getAirport() const { return airport_; }
    double getShare() const { return share_; }
    int getDailyFlights() const { return dailyFlights_; }

private:
    Airport* airport_;
    double share_;
    int dailyFlights_;
};

/** @brief Completed or planned maintenance work. */
class MaintenanceRecord {
public:
    MaintenanceRecord();
    MaintenanceRecord(Aircraft* aircraft, Mechanic* mechanic, Date date,
                      std::string type, Money cost);

    void complete();
    Money calculateCost() const;
    bool isOverdue(const Date& today) const;
    std::string describe() const;

    Aircraft* getAircraft() const { return aircraft_; }
    Mechanic* getMechanic() const { return mechanic_; }
    Date getDate() const { return date_; }
    std::string getType() const { return type_; }
    bool isCompleted() const { return completed_; }
    Money getCost() const { return cost_; }

private:
    Aircraft* aircraft_;
    Mechanic* mechanic_;
    Date date_;
    std::string type_;
    Money cost_;
    bool completed_;
};

/** @brief Recurring maintenance schedule of an aircraft. */
class MaintenanceSchedule {
public:
    MaintenanceSchedule();
    MaintenanceSchedule(Aircraft* aircraft, int intervalDays, Date lastCheck);

    Date scheduleNext() const;
    bool isDue(const Date& today) const;
    void postpone(int days);

    Aircraft* getAircraft() const { return aircraft_; }
    int getIntervalDays() const { return intervalDays_; }
    Date getLastCheck() const { return lastCheck_; }

private:
    Aircraft* aircraft_;
    int intervalDays_;
    Date lastCheck_;
};

/** @brief Operational log of a flight. */
class FlightLog {
public:
    FlightLog();
    explicit FlightLog(Flight* flight);

    void addEntry(const std::string& entry);
    void close();
    int duration() const;
    std::string summary() const;

    Flight* getFlight() const { return flight_; }
    std::vector<std::string> getEntries() const { return entries_; }
    bool isClosed() const { return closed_; }

private:
    Flight* flight_;
    std::vector<std::string> entries_;
    bool closed_;
};

/** @brief Safety or service incident on a flight. */
class IncidentReport {
public:
    IncidentReport();
    IncidentReport(Flight* flight, int severity, std::string description);

    void escalate();
    void resolve();
    bool isCritical() const;

    Flight* getFlight() const { return flight_; }
    int getSeverity() const { return severity_; }
    std::string getDescription() const { return description_; }
    bool isResolved() const { return resolved_; }

private:
    Flight* flight_;
    int severity_;
    std::string description_;
    bool resolved_;
};

/** @brief Checklist for an emergency situation. */
class EmergencyProcedure {
public:
    EmergencyProcedure();
    EmergencyProcedure(std::string type, int durationMinutes);

    void addStep(const std::string& step);
    std::string execute() const;
    bool isComplete() const;

    std::string getType() const { return type_; }
    std::vector<std::string> getSteps() const { return steps_; }
    int getDurationMinutes() const { return durationMinutes_; }

private:
    std::string type_;
    std::vector<std::string> steps_;
    int durationMinutes_;
};

/** @brief Revenue and expenses for a period. */
class RevenueReport {
public:
    RevenueReport();
    explicit RevenueReport(std::string period);

    Money profit() const;
    double margin() const;
    void addRevenue(const Money& amount);
    void addExpense(const Money& amount);

    std::string getPeriod() const { return period_; }
    Money getRevenue() const { return revenue_; }
    Money getExpenses() const { return expenses_; }

private:
    std::string period_;
    Money revenue_;
    Money expenses_;
};

/** @brief Monthly crew roster. */
class CrewRoster {
public:
    CrewRoster();
    explicit CrewRoster(std::string month);

    void assign(CrewAssignment* assignment);
    bool unassign(const std::string& flightNumber);
    Crew* crewForFlight(const std::string& flightNumber) const;
    bool isCovered(const std::string& flightNumber) const;

    std::string getMonth() const { return month_; }
    std::vector<CrewAssignment*> getAssignments() const { return assignments_; }

private:
    std::vector<CrewAssignment*> assignments_;
    std::string month_;
};

/** @brief Root aggregate of the airline. */
class AirlineCompany {
public:
    AirlineCompany();
    explicit AirlineCompany(std::string name);

    void hire(Employee* employee);
    void addAircraft(Aircraft* aircraft);
    void addRoute(FlightRoute* route);
    void addHub(Hub* hub);
    std::vector<Flight*> findFlights(const std::string& originCode,
                                     const std::string& destinationCode) const;
    Money totalRevenue() const;
    Money paySalaries();
    int fleetSize() const;

    std::string getName() const { return name_; }
    std::vector<Aircraft*> getFleet() const { return fleet_; }
    std::vector<Employee*> getEmployees() const { return employees_; }
    std::vector<FlightRoute*> getRoutes() const { return routes_; }
    std::vector<Hub*> getHubs() const { return hubs_; }
    FlightSchedule getSchedule() const { return schedule_; }

private:
    std::string name_;
    std::vector<Aircraft*> fleet_;
    std::vector<Employee*> employees_;
    std::vector<FlightRoute*> routes_;
    std::vector<Hub*> hubs_;
    FlightSchedule schedule_;
    Money revenue_;
};

} // namespace airline

#endif // AIRLINE_AIRLINE_H
