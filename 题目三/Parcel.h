// =====================================================================
// Parcel.h —— 快递（题目二的继承体系）
// 题目二要求设计一套继承体系：物品基类 + 物品子类。
// 基类 Parcel 提供共享属性和"虚函数 getPrice()"用于多态计算价格。
//
// 子类：
//   · FragileParcel  易碎品  8 元/kg  附带重量
//   · BookParcel     图书    2 元/本  附带本数
//   · NormalParcel   普通    5 元/kg  附带重量
//
// 状态：
//   PENDING_PICKUP  待揽收
//   PENDING_RECEIVE 待签收
//   SIGNED          已签收
//
// 序列化：
//   <category>|<id>|<sender>|<receiver>|<sendTime>|<recvTime>|<status>|
//     <courier>|<description>|<price>|<extra...>
//   extra 字段由子类自行决定（重量 / 本数）。
// =====================================================================
#ifndef PARCEL_H
#define PARCEL_H

#include <memory>
#include <string>
#include <vector>

class Parcel {
public:
    enum Status { PENDING_PICKUP, PENDING_RECEIVE, SIGNED };

protected:
    std::string id_;
    std::string sender_;
    std::string receiver_;
    std::string sendTime_;
    std::string receiveTime_;
    Status      status_;
    std::string courier_;       // 已分配的快递员 username；未分配为 "-"
    std::string description_;
    double      price_;         // 创建时由子类 getPrice() 计算并存入

public:
    Parcel();
    Parcel(const std::string& id,
           const std::string& sender,
           const std::string& receiver,
           const std::string& sendTime,
           const std::string& description);
    virtual ~Parcel();

    // ---- 多态接口 ----
    // 关键虚函数：计算运费。三种子类按各自规则给出价格。
    virtual double      getPrice() const = 0;
    // 类别字符串，序列化时作为第一列写出。
    virtual std::string category() const = 0;
    // 子类自有数据的序列化字符串（不含分隔符前缀）。
    virtual std::string extraSerialize() const = 0;
    // 子类自有数据的反序列化（v[10] 起为子类字段）。
    virtual bool        extraDeserialize(const std::vector<std::string>& v);

    // ---- 通用访问器 ----
    const std::string& getId()          const;
    const std::string& getSender()      const;
    const std::string& getReceiver()    const;
    const std::string& getSendTime()    const;
    const std::string& getReceiveTime() const;
    Status             getStatus()      const;
    const std::string& getCourier()     const;
    const std::string& getDescription() const;
    double             getCachedPrice() const;

    // ---- 状态变更 ----
    void assignCourier(const std::string& cu);
    void markPickedUp();                          // 待揽收 -> 待签收
    void markSigned(const std::string& time);     // 待签收 -> 已签收
    void cachePrice(double v);                    // 创建时把 getPrice() 缓存

    // ---- 工具 ----
    std::string statusStr() const;
    std::string serialize() const;
    std::string toReadable() const;

    // 从一行文本反序列化为合适的子类对象（多态工厂）。
    static std::shared_ptr<Parcel> parseLine(const std::string& line);
};

#endif // PARCEL_H
