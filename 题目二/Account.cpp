// =====================================================================
// Account.cpp
// =====================================================================
#include "Account.h"
#include "Util.h"

#include <vector>

Account::Account() : balance_(0.0) {}

Account::Account(const std::string& username,
                 const std::string& password,
                 const std::string& name,
                 const std::string& phone,
                 double balance,
                 const std::string& address)
    : username_(username), password_(password), name_(name),
      phone_(phone), balance_(balance), address_(address) {}

Account::~Account() = default;

const std::string& Account::getUsername() const { return username_; }
const std::string& Account::getName()     const { return name_; }
const std::string& Account::getPhone()    const { return phone_; }
const std::string& Account::getAddress()  const { return address_; }
double             Account::getBalance()  const { return balance_; }

void Account::setName(const std::string& v)     { name_ = v; }
void Account::setPhone(const std::string& v)    { phone_ = v; }
void Account::setAddress(const std::string& v)  { address_ = v; }
void Account::setPassword(const std::string& v) { password_ = v; }

bool Account::checkPassword(const std::string& p) const {
    return password_ == p;
}

bool Account::deduct(double amount) {
    if (amount < 0 || balance_ < amount) return false;
    balance_ -= amount;
    return true;
}

void Account::deposit(double amount) {
    if (amount > 0) balance_ += amount;
}

std::string Account::serialize() const {
    // 通用的 6 个字段，由子类负责拼接最终 role|... 形式。
    std::vector<std::string> v = {
        username_, password_, name_, phone_,
        std::to_string(balance_), address_
    };
    return Util::join(v, '|');
}
