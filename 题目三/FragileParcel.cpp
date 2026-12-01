// =====================================================================
// FragileParcel.cpp
// =====================================================================
#include "FragileParcel.h"
#include "Util.h"

FragileParcel::FragileParcel() : weightKg_(0.0) {}

FragileParcel::FragileParcel(const std::string& id,
                             const std::string& sender,
                             const std::string& receiver,
                             const std::string& sendTime,
                             const std::string& description,
                             double weightKg)
    : Parcel(id, sender, receiver, sendTime, description),
      weightKg_(weightKg) {}

double FragileParcel::getPrice() const { return 8.0 * weightKg_; }
std::string FragileParcel::category() const { return "FRAGILE"; }
std::string FragileParcel::extraSerialize() const {
    return std::string("weightKg=") + std::to_string(weightKg_);
}

bool FragileParcel::extraDeserialize(const std::vector<std::string>& v) {
    if (v.size() < 11) return false;
    auto kv = Util::split(v[10], '=');
    if (kv.size() < 2) return false;
    weightKg_ = Util::parseDouble(kv[1]);
    return true;
}

double FragileParcel::getWeightKg() const { return weightKg_; }
