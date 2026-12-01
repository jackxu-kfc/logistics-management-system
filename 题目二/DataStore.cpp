// =====================================================================
// DataStore.cpp —— 题目二实现
// =====================================================================
#include "DataStore.h"
#include "Admin.h"
#include "Courier.h"
#include "User.h"
#include "Util.h"

#include <fstream>
#include <iomanip>
#include <sstream>

DataStore::DataStore() : parcelCounter_(0) {}

void DataStore::init(const std::string& accountsFile,
                     const std::string& parcelsFile,
                     const std::string& counterFile) {
    accountsFile_ = accountsFile;
    parcelsFile_  = parcelsFile;
    counterFile_  = counterFile;

    // 账户
    std::ifstream af(accountsFile_);
    if (af.is_open()) {
        std::string line;
        while (std::getline(af, line)) {
            line = Util::trim(line);
            if (line.empty()) continue;
            auto v = Util::split(line, '|');
            if (v.size() < 7) continue;
            const std::string& role = v[0];
            std::shared_ptr<Account> acc;
            if (role == "ADMIN") {
                acc = std::make_shared<Admin>(v[1], v[2], v[3],
                                              Util::parseDouble(v[5]));
            } else if (role == "USER") {
                acc = std::make_shared<User>(v[1], v[2], v[3], v[4],
                                             Util::parseDouble(v[5]), v[6]);
            } else if (role == "COURIER") {
                acc = std::make_shared<Courier>(v[1], v[2], v[3], v[4],
                                                Util::parseDouble(v[5]));
            } else {
                continue;
            }
            accounts_[acc->getUsername()] = acc;
        }
    }
    bool hasAdmin = false;
    for (auto& kv : accounts_) {
        if (kv.second->role() == "ADMIN") { hasAdmin = true; break; }
    }
    if (!hasAdmin) {
        auto admin = std::make_shared<Admin>("admin", "admin123",
                                             "系统管理员", 0.0);
        accounts_[admin->getUsername()] = admin;
    }

    // 快递（多态）
    std::ifstream pf(parcelsFile_);
    if (pf.is_open()) {
        std::string line;
        while (std::getline(pf, line)) {
            line = Util::trim(line);
            if (line.empty()) continue;
            auto p = Parcel::parseLine(line);
            if (p) parcels_.push_back(p);
        }
    }

    // 计数器
    std::ifstream cf(counterFile_);
    if (cf.is_open()) {
        cf >> parcelCounter_;
        if (!cf || parcelCounter_ < 0) parcelCounter_ = 0;
    }

    persistAll();
}

void DataStore::persistAll() const {
    std::ofstream af(accountsFile_);
    if (af.is_open()) {
        for (auto& kv : accounts_) {
            af << kv.second->role() << '|' << kv.second->serialize() << '\n';
        }
    }
    std::ofstream pf(parcelsFile_);
    if (pf.is_open()) {
        for (auto& p : parcels_) pf << p->serialize() << '\n';
    }
    std::ofstream cf(counterFile_);
    if (cf.is_open()) cf << parcelCounter_;
}

bool DataStore::hasAccount(const std::string& username) const {
    return accounts_.find(username) != accounts_.end();
}

std::shared_ptr<Account> DataStore::getAccount(const std::string& username) const {
    auto it = accounts_.find(username);
    if (it == accounts_.end()) return nullptr;
    return it->second;
}

void DataStore::addAccount(std::shared_ptr<Account> a) {
    accounts_[a->getUsername()] = a;
}

bool DataStore::removeAccount(const std::string& username) {
    auto it = accounts_.find(username);
    if (it == accounts_.end()) return false;
    accounts_.erase(it);
    return true;
}

std::vector<std::shared_ptr<Account>>
DataStore::listAccountsByRole(const std::string& role) const {
    std::vector<std::shared_ptr<Account>> out;
    for (auto& kv : accounts_) {
        if (kv.second->role() == role) out.push_back(kv.second);
    }
    return out;
}

std::shared_ptr<Account> DataStore::findAdmin() const {
    for (auto& kv : accounts_) {
        if (kv.second->role() == "ADMIN") return kv.second;
    }
    return nullptr;
}

std::string DataStore::generateParcelId() {
    ++parcelCounter_;
    std::ostringstream os;
    os << "SF" << std::setw(8) << std::setfill('0') << parcelCounter_;
    return os.str();
}

void DataStore::addParcel(std::shared_ptr<Parcel> p) {
    parcels_.push_back(p);
}

std::shared_ptr<Parcel> DataStore::getParcel(const std::string& id) const {
    for (auto& p : parcels_) if (p->getId() == id) return p;
    return nullptr;
}

const std::vector<std::shared_ptr<Parcel>>& DataStore::allParcels() const {
    return parcels_;
}
