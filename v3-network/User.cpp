// =====================================================================
// User.cpp
// =====================================================================
#include "User.h"

User::User() = default;

User::User(const std::string& username,
           const std::string& password,
           const std::string& name,
           const std::string& phone,
           double balance,
           const std::string& address)
    : Account(username, password, name, phone, balance, address) {}

std::string User::role() const { return "USER"; }
