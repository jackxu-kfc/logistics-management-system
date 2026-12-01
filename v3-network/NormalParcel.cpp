// =====================================================================
// NormalParcel.cpp
// =====================================================================
#include "NormalParcel.h"
#include "Util.h"

NormalParcel::NormalParcel() : weightKg_(0.0) {}

NormalParcel::NormalParcel(const std::string& id,
                           const std::string& sender,
                           const std::string& receiver,
                           const std::string& sendTime,
                           const std::string& description,
                           double weightKg)
    : Parcel(id, sender, receiver, sendTime, description),
      weightKg_(weightKg) {}

double NormalParcel::getPrice() const { return 5.0 * weightKg_; }
std::string NormalParcel::category() const { return "NORMAL"; }
std::string NormalParcel::extraSerialize() const {
    return std::string("weightKg=") + std::to_string(weightKg_);
}

bool NormalParcel::extraDeserialize(const std::vector<std::string>& v) {
    if (v.size() < 11) return false;
    auto kv = Util::split(v[10], '=');
    if (kv.size() < 2) return false;
    weightKg_ = Util::parseDouble(kv[1]);
    return true;
}

double NormalParcel::getWeightKg() const { return weightKg_; }
