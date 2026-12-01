// =====================================================================
// Admin.cpp
// =====================================================================
#include "Admin.h"

Admin::Admin() = default;

Admin::Admin(const std::string& username,
             const std::string& password,
             const std::string& name,
             double balance)
    : Account(username, password, name, "-", balance, "-") {}

std::string Admin::role() const { return "ADMIN"; }
