// =====================================================================
// Parcel.cpp
// =====================================================================
#include "Parcel.h"
#include "Util.h"

#include <sstream>
#include <vector>

Parcel::Parcel() : status_(PENDING_RECEIVE), price_(0.0) {}

Parcel::Parcel(const std::string& id,
               const std::string& sender,
               const std::string& receiver,
               const std::string& sendTime,
               const std::string& description,
               double price)
    : id_(id), sender_(sender), receiver_(receiver),
      sendTime_(sendTime), receiveTime_("-"),
      status_(PENDING_RECEIVE),
      description_(description), price_(price) {}

Parcel::~Parcel() = default;

const std::string& Parcel::getId()          const { return id_; }
const std::string& Parcel::getSender()      const { return sender_; }
const std::string& Parcel::getReceiver()    const { return receiver_; }
const std::string& Parcel::getSendTime()    const { return sendTime_; }
const std::string& Parcel::getReceiveTime() const { return receiveTime_; }
Parcel::Status     Parcel::getStatus()      const { return status_; }
const std::string& Parcel::getDescription() const { return description_; }
double             Parcel::getPrice()       const { return price_; }

void Parcel::markSigned(const std::string& time) {
    status_ = SIGNED;
    receiveTime_ = time;
}

std::string Parcel::statusStr() const {
    switch (status_) {
        case PENDING_PICKUP:  return "待揽收";
        case PENDING_RECEIVE: return "待签收";
        case SIGNED:          return "已签收";
    }
    return "未知";
}

std::string Parcel::serialize() const {
    std::vector<std::string> v = {
        id_, sender_, receiver_, sendTime_, receiveTime_,
        std::to_string(static_cast<int>(status_)),
        description_, std::to_string(price_)
    };
    return Util::join(v, '|');
}

bool Parcel::deserialize(const std::string& line) {
    auto v = Util::split(line, '|');
    if (v.size() < 8) return false;
    id_           = v[0];
    sender_       = v[1];
    receiver_     = v[2];
    sendTime_     = v[3];
    receiveTime_  = v[4];
    int s         = std::stoi(v[5]);
    status_       = static_cast<Status>(s);
    description_  = v[6];
    price_        = Util::parseDouble(v[7]);
    return true;
}

std::string Parcel::toReadable() const {
    std::ostringstream os;
    os << "  单号: " << id_
       << "\n  状态: " << statusStr()
       << "\n  寄件人: " << sender_
       << "\n  收件人: " << receiver_
       << "\n  寄件时间: " << sendTime_
       << "\n  签收时间: " << receiveTime_
       << "\n  描述: " << description_
       << "\n  费用: " << price_ << " 元";
    return os.str();
}
