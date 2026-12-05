/**
 * @file Common/ContactInfo.cpp
 * @brief Implementation of ContactInfo.
 */

#include "airline/Airline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iomanip>
#include <sstream>

#include "Internal.h"

namespace airline {

ContactInfo::ContactInfo() = default;

ContactInfo::ContactInfo(std::string phone, std::string email, std::string emergencyPhone)
    : phone_(std::move(phone)), email_(std::move(email)),
      emergencyPhone_(std::move(emergencyPhone)) {}

bool ContactInfo::isValidEmail() const {
    const std::size_t at = email_.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email_.size()) {
        return false;
    }
    return email_.find('.', at) != std::string::npos;
}

std::string ContactInfo::maskedPhone() const {
    if (phone_.size() <= 4) {
        return "****";
    }
    return phone_.substr(0, 2) + "***" + phone_.substr(phone_.size() - 2);
}

bool ContactInfo::updateEmail(const std::string& email) {
    const std::string previous = email_;
    email_ = email;
    if (!isValidEmail()) {
        email_ = previous;
        return false;
    }
    return true;
}

bool ContactInfo::updatePhone(const std::string& phone) {
    if (phone.size() < 5) {
        return false;
    }
    phone_ = phone;
    return true;
}

} // namespace airline
