/**
 * @file Services/CateringOrder.h
 * @brief Declaration of CateringOrder.
 */

#ifndef AIRLINE_SERVICES_CATERINGORDER_H
#define AIRLINE_SERVICES_CATERINGORDER_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Services/Meal.h"

namespace airline {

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

} // namespace airline

#endif // AIRLINE_SERVICES_CATERINGORDER_H
