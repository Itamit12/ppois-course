/**
 * @file Common/ContactInfo.h
 * @brief Declaration of ContactInfo.
 */

#ifndef AIRLINE_COMMON_CONTACTINFO_H
#define AIRLINE_COMMON_CONTACTINFO_H

#include <string>
#include <vector>

#include "airline/Fwd.h"

namespace airline {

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

} // namespace airline

#endif // AIRLINE_COMMON_CONTACTINFO_H
