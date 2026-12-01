// =====================================================================
// DataStore.h —— 数据持久化与内存索引
// 集中管理"账户列表（含 admin）"和"快递列表"，并负责 load/save 文件。
// 业务层（LogisticsSystem）通过 DataStore 访问数据，避免各处直接读写文件。
//
// 文件格式（行内字段以 '|' 分隔）：
//   accounts.txt  : <role>|<username>|<password>|<name>|<phone>|<balance>|<address>
//   parcels.txt   : <id>|<sender>|<receiver>|<sendTime>|<recvTime>|<status>|<desc>|<price>
//   counter.txt   : 单号自增计数（仅一个整数）
// =====================================================================
#ifndef DATASTORE_H
#define DATASTORE_H

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Account.h"
#include "Parcel.h"

class DataStore {
private:
    std::map<std::string, std::shared_ptr<Account>> accounts_; // username -> account
    std::vector<std::shared_ptr<Parcel>>            parcels_;
    long long                                       parcelCounter_; // 用于生成单号

    std::string accountsFile_;
    std::string parcelsFile_;
    std::string counterFile_;

public:
    DataStore();

    // 设置文件路径并加载所有数据。若 accounts 文件中没有 admin，
    // 自动创建一个默认 admin（admin/admin123），余额 0。
    void init(const std::string& accountsFile,
              const std::string& parcelsFile,
              const std::string& counterFile);

    // 写盘（账户、快递、计数器）。每次状态变更后由业务层调用。
    void persistAll() const;

    // 账户接口
    bool                       hasAccount(const std::string& username) const;
    std::shared_ptr<Account>   getAccount(const std::string& username) const;
    void                       addAccount(std::shared_ptr<Account> a);
    std::vector<std::shared_ptr<Account>> listAccountsByRole(
            const std::string& role) const;
    std::shared_ptr<Account>   findAdmin() const;

    // 快递接口
    std::string                generateParcelId();
    void                       addParcel(std::shared_ptr<Parcel> p);
    std::shared_ptr<Parcel>    getParcel(const std::string& id) const;
    const std::vector<std::shared_ptr<Parcel>>& allParcels() const;
};

#endif // DATASTORE_H
