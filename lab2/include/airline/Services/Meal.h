/**
 * @file Services/Meal.h
 * @brief Declaration of Meal.
 */

#ifndef AIRLINE_SERVICES_MEAL_H
#define AIRLINE_SERVICES_MEAL_H

#include <string>
#include <vector>

#include "airline/Fwd.h"
#include "airline/Common/Money.h"

namespace airline {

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

} // namespace airline

#endif // AIRLINE_SERVICES_MEAL_H
