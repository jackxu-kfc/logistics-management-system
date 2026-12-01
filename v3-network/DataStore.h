// =====================================================================
// DataStore.h —— 题目二的数据存取层
// 在题目一基础上加入"快递员账户"角色，并支持多态 Parcel 子类。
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
    std::map<std::string, std::shared_ptr<Account>> accounts_;
    std::vector<std::shared_ptr<Parcel>>            parcels_;
    long long                                       parcelCounter_;

    std::string accountsFile_;
    std::string parcelsFile_;
    std::string counterFile_;

public:
    DataStore();

    // 加载文件并初始化默认管理员（如缺失）
    void init(const std::string& accountsFile,
              const std::string& parcelsFile,
              const std::string& counterFile);

    // 持久化全部数据
    void persistAll() const;

    // ---- 账户接口 ----
    bool                        hasAccount(const std::string& username) const;
    std::shared_ptr<Account>    getAccount(const std::string& username) const;
    void                        addAccount(std::shared_ptr<Account> a);
    bool                        removeAccount(const std::string& username);
    std::vector<std::shared_ptr<Account>>
                                listAccountsByRole(const std::string& role) const;
    std::shared_ptr<Account>    findAdmin() const;

    // ---- 快递接口 ----
    std::string                 generateParcelId();
    void                        addParcel(std::shared_ptr<Parcel> p);
    std::shared_ptr<Parcel>     getParcel(const std::string& id) const;
    const std::vector<std::shared_ptr<Parcel>>& allParcels() const;
};

#endif // DATASTORE_H
