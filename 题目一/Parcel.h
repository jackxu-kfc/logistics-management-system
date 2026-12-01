// =====================================================================
// Parcel.h —— 快递（物品）类
// 题目一中所有快递价格固定 15 元，所以此处 Parcel 不需要继承体系；
// 题目二会派生出 FragileParcel/BookParcel/NormalParcel。
//
// 状态：
//   PENDING_RECEIVE：待签收（题目一只用此状态和 SIGNED）
//   SIGNED        ：已签收
// （PENDING_PICKUP 待揽收会在题目二中加入。）
// =====================================================================
#ifndef PARCEL_H
#define PARCEL_H

#include <string>

class Parcel {
public:
    enum Status { PENDING_PICKUP, PENDING_RECEIVE, SIGNED };

protected:
    std::string id_;             // 快递单号，全局唯一
    std::string sender_;         // 寄件人 username
    std::string receiver_;       // 收件人 username
    std::string sendTime_;       // 寄件时间
    std::string receiveTime_;    // 签收时间，未签收为 "-"
    Status      status_;         // 当前状态
    std::string description_;    // 物品描述
    double      price_;          // 此次寄送的费用（题目一固定 15）

public:
    Parcel();
    Parcel(const std::string& id,
           const std::string& sender,
           const std::string& receiver,
           const std::string& sendTime,
           const std::string& description,
           double price);
    virtual ~Parcel();

    // 只读访问器
    const std::string& getId()          const;
    const std::string& getSender()      const;
    const std::string& getReceiver()    const;
    const std::string& getSendTime()    const;
    const std::string& getReceiveTime() const;
    Status             getStatus()      const;
    const std::string& getDescription() const;
    double             getPrice()       const;

    // 状态变更
    void markSigned(const std::string& time);

    // 状态字符串描述（中文）
    std::string statusStr() const;

    // 序列化为单行字符串
    std::string serialize() const;

    // 从单行字符串解析回来。返回是否解析成功。
    bool deserialize(const std::string& line);

    // 给当前快递格式化为多行可读文本（用于打印清单/详情）。
    std::string toReadable() const;
};

#endif // PARCEL_H
