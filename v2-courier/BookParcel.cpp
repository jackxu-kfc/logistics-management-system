// =====================================================================
// BookParcel.cpp
// =====================================================================
#include "BookParcel.h"
#include "Util.h"

BookParcel::BookParcel() : count_(0) {}

BookParcel::BookParcel(const std::string& id,
                       const std::string& sender,
                       const std::string& receiver,
                       const std::string& sendTime,
                       const std::string& description,
                       int count)
    : Parcel(id, sender, receiver, sendTime, description),
      count_(count) {}

double BookParcel::getPrice() const { return 2.0 * count_; }
std::string BookParcel::category() const { return "BOOK"; }
std::string BookParcel::extraSerialize() const {
    return std::string("count=") + std::to_string(count_);
}

bool BookParcel::extraDeserialize(const std::vector<std::string>& v) {
    if (v.size() < 11) return false;
    auto kv = Util::split(v[10], '=');
    if (kv.size() < 2) return false;
    count_ = static_cast<int>(Util::parseDouble(kv[1]));
    return true;
}

int BookParcel::getCount() const { return count_; }
