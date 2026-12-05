/**
 * @file Services/CateringOrder.cpp
 * @brief Implementation of CateringOrder.
 */

#include "airline/Airline.h"

#include <sstream>

#include "Internal.h"

namespace airline {

CateringOrder::CateringOrder() : flight_(nullptr), delivered_(false) {}

CateringOrder::CateringOrder(Flight* flight) : flight_(flight), delivered_(false) {}

void CateringOrder::addMeal(const Meal& meal) {
    if (delivered_) {
        throw BookingException("Catering order is already delivered");
    }
    meals_.push_back(meal);
}

int CateringOrder::totalCalories() const {
    int total = 0;
    for (const Meal& meal : meals_) {
        total += meal.getCalories();
    }
    return total;
}

void CateringOrder::markDelivered() {
    if (meals_.empty()) {
        throw BookingException("Cannot deliver an empty catering order");
    }
    delivered_ = true;
}

Money CateringOrder::cost() const {
    Money total(0.0, "RUB");
    for (const Meal& meal : meals_) {
        total = total.add(meal.getPrice());
    }
    return total;
}

} // namespace airline
