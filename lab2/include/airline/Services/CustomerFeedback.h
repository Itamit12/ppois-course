/**
 * @file Services/CustomerFeedback.h
 * @brief Declaration of CustomerFeedback.
 */

#ifndef AIRLINE_SERVICES_CUSTOMERFEEDBACK_H
#define AIRLINE_SERVICES_CUSTOMERFEEDBACK_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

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

} // namespace airline

#endif // AIRLINE_SERVICES_CUSTOMERFEEDBACK_H
