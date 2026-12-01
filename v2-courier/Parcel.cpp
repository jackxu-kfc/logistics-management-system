// =====================================================================
// Parcel.cpp —— 物品基类的通用实现
// =====================================================================
#include "Parcel.h"
#include "Util.h"

#include <sstream>

// 这些子类在工厂方法 parseLine 中需要 #include
#include "FragileParcel.h"
#include "BookParcel.h"
#include "NormalParcel.h"

Parcel::Parcel() : status_(PENDING_PICKUP), price_(0.0) {}

Parcel::Parcel(const std::string& id,
               const std::string& sender,
               const std::string& receiver,
               const std::string& sendTime,
               const std::string& description)
    : id_(id), sender_(sender), receiver_(receiver),
      sendTime_(sendTime), receiveTime_("-"),
      status_(PENDING_PICKUP), courier_("-"),
      description_(description), price_(0.0) {}

Parcel::~Parcel() = default;

bool Parcel::extraDeserialize(const std::vector<std::string>& /*v*/) {
    return true; // 默认无 extra
}

const std::string& Parcel::getId()          const { return id_; }
const std::string& Parcel::getSender()      const { return sender_; }
const std::string& Parcel::getReceiver()    const { return receiver_; }
const std::string& Parcel::getSendTime()    const { return sendTime_; }
const std::string& Parcel::getReceiveTime() const { return receiveTime_; }
Parcel::Status     Parcel::getStatus()      const { return status_; }
const std::string& Parcel::getCourier()     const { return courier_; }
const std::string& Parcel::getDescription() const { return description_; }
double             Parcel::getCachedPrice() const { return price_; }

void Parcel::assignCourier(const std::string& cu) { courier_ = cu; }
void Parcel::markPickedUp()                       { status_ = PENDING_RECEIVE; }
void Parcel::markSigned(const std::string& time) {
    status_ = SIGNED;
    receiveTime_ = time;
}
void Parcel::cachePrice(double v) { price_ = v; }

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
        category(), id_, sender_, receiver_, sendTime_, receiveTime_,
        std::to_string(static_cast<int>(status_)),
        courier_, description_, std::to_string(price_)
    };
    std::string base = Util::join(v, '|');
    std::string ext  = extraSerialize();
    if (!ext.empty()) base += '|' + ext;
    return base;
}

std::string Parcel::toReadable() const {
    std::ostringstream os;
    os << "  单号: "    << id_
       << "\n  类别: "  << category()
       << "\n  状态: "  << statusStr()
       << "\n  寄件人: "<< sender_
       << "\n  收件人: "<< receiver_
       << "\n  快递员: "<< courier_
       << "\n  寄件时间: "<< sendTime_
       << "\n  签收时间: "<< receiveTime_
       << "\n  描述: "  << description_
       << "\n  费用: "  << price_ << " 元"
       << "\n  详情: "  << extraSerialize();
    return os.str();
}

std::shared_ptr<Parcel> Parcel::parseLine(const std::string& line) {
    auto v = Util::split(line, '|');
    if (v.size() < 10) return nullptr;
    const std::string& cat = v[0];

    std::shared_ptr<Parcel> p;
    if      (cat == "FRAGILE") p = std::make_shared<FragileParcel>();
    else if (cat == "BOOK")    p = std::make_shared<BookParcel>();
    else if (cat == "NORMAL")  p = std::make_shared<NormalParcel>();
    else return nullptr;

    p->id_           = v[1];
    p->sender_       = v[2];
    p->receiver_     = v[3];
    p->sendTime_     = v[4];
    p->receiveTime_  = v[5];
    p->status_       = static_cast<Status>(std::stoi(v[6]));
    p->courier_      = v[7];
    p->description_  = v[8];
    p->price_        = Util::parseDouble(v[9]);
    if (!p->extraDeserialize(v)) return nullptr;
    return p;
}
