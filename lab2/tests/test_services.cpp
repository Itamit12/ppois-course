/**
 * @file test_services.cpp
 * @brief Unit tests for the airline services module.
 */

#include "airline/Airline.h"

#include <gtest/gtest.h>

using namespace airline;

namespace {

Passenger makeServicesPassenger() {
    Passport passport("4510123456", "MVD Moscow", Date(10, 1, 2020), Date(10, 1, 2030),
                      "Russian");
    ContactInfo contact("+7-900-123-45-67", "services@example.com", "+7-900-765-43-21");
    Person person("Anna", "Service", Date(1, 1, 1990), passport, contact);
    return Passenger(person, 23.0);
}

} // namespace

TEST(ServicesBaggage, DefaultStateAndGetters) {
    const Baggage baggage;
    EXPECT_TRUE(baggage.getTag().empty());
    EXPECT_DOUBLE_EQ(baggage.getWeight(), 0.0);
    EXPECT_TRUE(baggage.getDimensions().empty());
    EXPECT_EQ(baggage.getPassenger(), nullptr);
    EXPECT_EQ(baggage.getStatus(), "Registered");
    EXPECT_TRUE(baggage.checkWeight(23.0));
    EXPECT_FALSE(baggage.isOverweight(23.0));
    EXPECT_DOUBLE_EQ(baggage.calculateFee(23.0, 10.0).getAmount(), 0.0);
}

TEST(ServicesBaggage, WeightLimitAndFeeCalculation) {
    Passenger passenger = makeServicesPassenger();
    Baggage baggage("BAG-100", 30.0, "80x50x30", &passenger);
    EXPECT_EQ(baggage.getTag(), "BAG-100");
    EXPECT_DOUBLE_EQ(baggage.getWeight(), 30.0);
    EXPECT_EQ(baggage.getDimensions(), "80x50x30");
    EXPECT_EQ(baggage.getPassenger(), &passenger);
    EXPECT_TRUE(baggage.isOverweight(23.0));
    EXPECT_THROW(baggage.checkWeight(23.0), BaggageLimitExceededException);
    EXPECT_DOUBLE_EQ(baggage.calculateFee(23.0, 10.0).getAmount(), 70.0);
    EXPECT_EQ(baggage.calculateFee(23.0, 10.0).getCurrency(), "RUB");
}

TEST(ServicesBaggage, InvalidLimitAndRateThrow) {
    Baggage baggage("BAG-101", 20.0, "70x40x20", nullptr);
    EXPECT_THROW(baggage.checkWeight(0.0), BaggageLimitExceededException);
    EXPECT_THROW(baggage.checkWeight(-5.0), BaggageLimitExceededException);
    EXPECT_THROW(baggage.calculateFee(23.0, -1.0), BaggageLimitExceededException);
    EXPECT_TRUE(baggage.checkWeight(23.0));
}

TEST(ServicesBaggage, TrackingUpdatesStatus) {
    Baggage baggage("BAG-102", 15.0, "60x40x20", nullptr);
    baggage.track("Loaded");
    EXPECT_EQ(baggage.getStatus(), "Loaded");
    EXPECT_THROW(baggage.track(""), AirlineException);
    EXPECT_EQ(baggage.getStatus(), "Loaded");
}

TEST(ServicesCargo, DefaultStateIsInvalid) {
    const Cargo cargo;
    EXPECT_TRUE(cargo.getId().empty());
    EXPECT_DOUBLE_EQ(cargo.getWeight(), 0.0);
    EXPECT_DOUBLE_EQ(cargo.getVolume(), 0.0);
    EXPECT_TRUE(cargo.getType().empty());
    EXPECT_FALSE(cargo.isDangerous());
    EXPECT_FALSE(cargo.validate());
    EXPECT_THROW(cargo.calculateCost(5.0), InvalidCargoException);
}

TEST(ServicesCargo, RegularCargoCostAndDescription) {
    const Cargo cargo("CG-100", 100.0, 2.0, "General", false);
    EXPECT_EQ(cargo.getId(), "CG-100");
    EXPECT_DOUBLE_EQ(cargo.getWeight(), 100.0);
    EXPECT_DOUBLE_EQ(cargo.getVolume(), 2.0);
    EXPECT_EQ(cargo.getType(), "General");
    EXPECT_TRUE(cargo.validate());
    EXPECT_FALSE(cargo.isDangerous());
    EXPECT_DOUBLE_EQ(cargo.calculateCost(5.0).getAmount(), 520.0);
    const std::string description = cargo.describe();
    EXPECT_NE(description.find("CG-100"), std::string::npos);
    EXPECT_EQ(description.find("dangerous goods"), std::string::npos);
}

TEST(ServicesCargo, DangerousCargoAppliesSurcharge) {
    const Cargo cargo("CG-101", 100.0, 2.0, "Hazard", true);
    EXPECT_TRUE(cargo.isDangerous());
    EXPECT_TRUE(cargo.validate());
    EXPECT_DOUBLE_EQ(cargo.calculateCost(5.0).getAmount(), 780.0);
    EXPECT_NE(cargo.describe().find("dangerous goods"), std::string::npos);
}

TEST(ServicesCargo, InvalidFieldsRejectCost) {
    const Cargo emptyId("", 100.0, 2.0, "General", false);
    const Cargo zeroWeight("CG-102", 0.0, 2.0, "General", false);
    const Cargo zeroVolume("CG-103", 100.0, 0.0, "General", false);
    const Cargo emptyType("CG-104", 100.0, 2.0, "", false);
    EXPECT_FALSE(emptyId.validate());
    EXPECT_FALSE(zeroWeight.validate());
    EXPECT_FALSE(zeroVolume.validate());
    EXPECT_FALSE(emptyType.validate());
    EXPECT_THROW(emptyId.calculateCost(5.0), InvalidCargoException);
    EXPECT_THROW(zeroWeight.calculateCost(5.0), InvalidCargoException);
}

TEST(ServicesMeal, DefaultStateAndGetters) {
    const Meal meal;
    EXPECT_TRUE(meal.getType().empty());
    EXPECT_DOUBLE_EQ(meal.getPrice().getAmount(), 0.0);
    EXPECT_EQ(meal.getCalories(), 0);
    EXPECT_FALSE(meal.isVegetarian());
    EXPECT_NE(meal.describe().find("0 kcal"), std::string::npos);
    EXPECT_DOUBLE_EQ(meal.priceWithTax(10.0).getAmount(), 0.0);
}

TEST(ServicesMeal, RegularMealDescriptionAndTax) {
    const Meal meal("Chicken", Money(500.0, "RUB"), 650, false);
    EXPECT_EQ(meal.getType(), "Chicken");
    EXPECT_DOUBLE_EQ(meal.getPrice().getAmount(), 500.0);
    EXPECT_EQ(meal.getCalories(), 650);
    EXPECT_FALSE(meal.isVegetarian());
    const std::string description = meal.describe();
    EXPECT_NE(description.find("Chicken"), std::string::npos);
    EXPECT_NE(description.find("650 kcal"), std::string::npos);
    EXPECT_EQ(description.find("(vegetarian)"), std::string::npos);
    EXPECT_DOUBLE_EQ(meal.priceWithTax(20.0).getAmount(), 600.0);
}

TEST(ServicesMeal, VegetarianMealAndNegativeTax) {
    const Meal meal("Salad", Money(300.0, "RUB"), 200, true);
    EXPECT_TRUE(meal.isVegetarian());
    EXPECT_NE(meal.describe().find("(vegetarian)"), std::string::npos);
    EXPECT_THROW(meal.priceWithTax(-1.0), AirlineException);
}

TEST(ServicesCateringOrder, DefaultAndFlightConstructor) {
    const CateringOrder defaultOrder;
    EXPECT_EQ(defaultOrder.getFlight(), nullptr);
    EXPECT_TRUE(defaultOrder.getMeals().empty());
    EXPECT_FALSE(defaultOrder.isDelivered());
    EXPECT_EQ(defaultOrder.totalCalories(), 0);
    EXPECT_DOUBLE_EQ(defaultOrder.cost().getAmount(), 0.0);

    const CateringOrder orderWithFlight(static_cast<Flight*>(nullptr));
    EXPECT_EQ(orderWithFlight.getFlight(), nullptr);
    EXPECT_FALSE(orderWithFlight.isDelivered());
}

TEST(ServicesCateringOrder, MealsCaloriesCostAndDelivery) {
    CateringOrder order(static_cast<Flight*>(nullptr));
    const Meal first("Chicken", Money(300.0, "RUB"), 500, false);
    const Meal second("Salad", Money(200.0, "RUB"), 200, true);
    order.addMeal(first);
    order.addMeal(second);
    EXPECT_EQ(order.getMeals().size(), 2u);
    EXPECT_EQ(order.totalCalories(), 700);
    EXPECT_DOUBLE_EQ(order.cost().getAmount(), 500.0);
    order.markDelivered();
    EXPECT_TRUE(order.isDelivered());
    EXPECT_THROW(order.addMeal(first), BookingException);
}

TEST(ServicesCateringOrder, DeliveringEmptyOrderThrows) {
    CateringOrder order(static_cast<Flight*>(nullptr));
    EXPECT_THROW(order.markDelivered(), BookingException);
    EXPECT_FALSE(order.isDelivered());
}

TEST(ServicesCheckInDesk, DefaultStateAndGetters) {
    const CheckInDesk desk;
    EXPECT_EQ(desk.getNumber(), 0);
    EXPECT_EQ(desk.getTerminal(), nullptr);
    EXPECT_FALSE(desk.isOpen());
    EXPECT_EQ(desk.getQueue(), 0);
    EXPECT_EQ(desk.queueLength(), 0);
}

TEST(ServicesCheckInDesk, OpenQueueAndServePassenger) {
    Terminal terminal("D", 10);
    CheckInDesk desk(5, &terminal);
    EXPECT_EQ(desk.getNumber(), 5);
    EXPECT_EQ(desk.getTerminal(), &terminal);
    EXPECT_FALSE(desk.isOpen());
    desk.open();
    EXPECT_TRUE(desk.isOpen());
    desk.addToQueue(3);
    EXPECT_EQ(desk.queueLength(), 3);
    EXPECT_EQ(desk.getQueue(), 3);
    EXPECT_TRUE(desk.servePassenger());
    EXPECT_EQ(desk.queueLength(), 2);
    desk.close();
    EXPECT_FALSE(desk.isOpen());
}

TEST(ServicesCheckInDesk, ClosedDeskAndNegativeQueueThrow) {
    CheckInDesk desk(6, nullptr);
    EXPECT_THROW(desk.servePassenger(), BookingException);
    EXPECT_THROW(desk.addToQueue(-1), BookingException);
    EXPECT_EQ(desk.queueLength(), 0);
}

TEST(ServicesCheckInDesk, EmptyQueueThrowsWhenOpen) {
    CheckInDesk desk(7, nullptr);
    desk.open();
    desk.addToQueue(0);
    EXPECT_THROW(desk.servePassenger(), BookingException);
    EXPECT_EQ(desk.queueLength(), 0);
}

TEST(ServicesCustomerFeedback, DefaultStateAndGetters) {
    const CustomerFeedback feedback;
    EXPECT_EQ(feedback.getPassenger(), nullptr);
    EXPECT_EQ(feedback.getRating(), 0);
    EXPECT_TRUE(feedback.getComment().empty());
    EXPECT_FALSE(feedback.isPositive());
    EXPECT_EQ(feedback.summary(), "Rating 0/5: ");
}

TEST(ServicesCustomerFeedback, PositiveFeedbackIsNotEscalated) {
    Passenger passenger = makeServicesPassenger();
    CustomerFeedback feedback(&passenger, 5, "Great flight");
    EXPECT_EQ(feedback.getPassenger(), &passenger);
    EXPECT_EQ(feedback.getRating(), 5);
    EXPECT_EQ(feedback.getComment(), "Great flight");
    EXPECT_TRUE(feedback.isPositive());
    EXPECT_FALSE(feedback.escalate());
    EXPECT_EQ(feedback.summary(), "Rating 5/5: Great flight");
}

TEST(ServicesCustomerFeedback, NegativeFeedbackIsEscalated) {
    CustomerFeedback feedback(nullptr, 2, "Lost baggage");
    EXPECT_FALSE(feedback.isPositive());
    EXPECT_TRUE(feedback.escalate());
    EXPECT_EQ(feedback.getComment(), "[ESCALATED] Lost baggage");
    EXPECT_NE(feedback.summary().find("[ESCALATED]"), std::string::npos);

    CustomerFeedback borderline(nullptr, 4, "Good");
    EXPECT_TRUE(borderline.isPositive());
    EXPECT_FALSE(borderline.escalate());
}
