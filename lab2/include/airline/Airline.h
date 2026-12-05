/**
 * @file Airline.h
 * @brief Umbrella header of the airline domain model.
 *
 * Declarations live in include/airline/<Module>/<Class>.h, implementations
 * in src/<Module>/<Class>.cpp. Include this header to get the whole model.
 *
 * @author Itamit
 * @date 2026
 */

#ifndef AIRLINE_AIRLINE_H
#define AIRLINE_AIRLINE_H

#include "Exceptions.h"
#include "Fwd.h"

#include "airline/Common/Date.h"
#include "airline/Common/Address.h"
#include "airline/Common/ContactInfo.h"
#include "airline/Common/Passport.h"
#include "airline/Common/Visa.h"
#include "airline/Common/Money.h"
#include "airline/Common/Person.h"
#include "airline/People/Employee.h"
#include "airline/People/Pilot.h"
#include "airline/People/FlightAttendant.h"
#include "airline/People/Mechanic.h"
#include "airline/People/Dispatcher.h"
#include "airline/People/Passenger.h"
#include "airline/People/Crew.h"
#include "airline/People/CrewAssignment.h"
#include "airline/Fleet/AircraftType.h"
#include "airline/Fleet/FuelTank.h"
#include "airline/Fleet/Engine.h"
#include "airline/Fleet/Aircraft.h"
#include "airline/Fleet/Airliner.h"
#include "airline/Fleet/CargoPlane.h"
#include "airline/Fleet/PrivateJet.h"
#include "airline/Fleet/Hangar.h"
#include "airline/Operations/Airport.h"
#include "airline/Operations/FlightRoute.h"
#include "airline/Operations/Flight.h"
#include "airline/Operations/FlightSchedule.h"
#include "airline/Operations/FlightPlan.h"
#include "airline/Operations/Runway.h"
#include "airline/Operations/Gate.h"
#include "airline/Operations/Terminal.h"
#include "airline/Operations/WeatherReport.h"
#include "airline/Operations/NavigationSystem.h"
#include "airline/Commerce/Seat.h"
#include "airline/Commerce/Ticket.h"
#include "airline/Commerce/Booking.h"
#include "airline/Commerce/BoardingPass.h"
#include "airline/Commerce/Fare.h"
#include "airline/Commerce/Payment.h"
#include "airline/Commerce/Invoice.h"
#include "airline/Commerce/RefundPolicy.h"
#include "airline/Commerce/PricingEngine.h"
#include "airline/Commerce/LoyaltyProgram.h"
#include "airline/Commerce/LoyaltyAccount.h"
#include "airline/Services/Baggage.h"
#include "airline/Services/Cargo.h"
#include "airline/Services/Meal.h"
#include "airline/Services/CateringOrder.h"
#include "airline/Services/CheckInDesk.h"
#include "airline/Services/CustomerFeedback.h"
#include "airline/Management/Department.h"
#include "airline/Management/Hub.h"
#include "airline/Management/MaintenanceRecord.h"
#include "airline/Management/MaintenanceSchedule.h"
#include "airline/Management/FlightLog.h"
#include "airline/Management/IncidentReport.h"
#include "airline/Management/EmergencyProcedure.h"
#include "airline/Management/RevenueReport.h"
#include "airline/Management/CrewRoster.h"
#include "airline/Management/AirlineCompany.h"

#endif // AIRLINE_AIRLINE_H
