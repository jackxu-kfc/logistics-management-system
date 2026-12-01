// =====================================================================
// Courier.cpp
// =====================================================================
#include "Courier.h"

Courier::Courier() = default;

Courier::Courier(const std::string& username,
                 const std::string& password,
                 const std::string& name,
                 const std::string& phone,
                 double balance)
    : Account(username, password, name, phone, balance, "-") {}

std::string Courier::role() const { return "COURIER"; }
