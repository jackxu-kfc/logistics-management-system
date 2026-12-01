// =====================================================================
// LogisticsSystem.h —— 题目二业务总入口
// 与题目一相比新增：
//   · 快递员注册/管理（管理员可添加/删除）
//   · 快递分类（易碎/图书/普通）
//   · 待揽收 -> 待签收 -> 已签收 三态流转
//   · 快递员揽收（管理员先分配，快递员再揽收，揽收后费率 50% 分账）
//   · 错误处理：余额不足、未分配、非法输入等
// =====================================================================
#ifndef LOGISTICSSYSTEM_H
#define LOGISTICSSYSTEM_H

#include <memory>
#include <string>

#include "DataStore.h"

class LogisticsSystem {
private:
    DataStore store_;

    // ---- 公共界面 ----
    void showWelcome() const;

    // ---- 注册/登录 ----
    void registerUser();
    bool loginByRole(const std::string& role);

    // ---- 用户菜单 ----
    void userMenu(std::shared_ptr<Account> u);
    void doChangePassword(std::shared_ptr<Account> u);
    void doShowBalance(std::shared_ptr<Account> u) const;
    void doRecharge(std::shared_ptr<Account> u);
    void doSendParcel(std::shared_ptr<Account> u);
    void doSignParcels(std::shared_ptr<Account> u);
    void doQueryMyParcels(std::shared_ptr<Account> u) const;

    // ---- 快递员菜单 ----
    void courierMenu(std::shared_ptr<Account> c);
    void doPickupParcels(std::shared_ptr<Account> c);
    void doQueryCourierParcels(std::shared_ptr<Account> c) const;

    // ---- 管理员菜单 ----
    void adminMenu(std::shared_ptr<Account> a);
    void doAddCourier();
    void doRemoveCourier();
    void doListAllCouriers() const;
    void doListAllUsers() const;
    void doListAllParcels() const;
    void doAssignCourier();
    void doQueryParcelsAdmin() const;

    // ---- 公共子流程 ----
    // 创建一个具体的 Parcel 子类（多态工厂的"输入版本"）。返回价格通过出参。
    std::shared_ptr<Parcel> createParcelInteractively(
            const std::string& sender,
            const std::string& receiver,
            const std::string& description) const;

    void printAccount(const std::shared_ptr<Account>& a) const;
    void printParcel (const std::shared_ptr<Parcel>&  p) const;

public:
    LogisticsSystem();
    void run();
};

#endif // LOGISTICSSYSTEM_H
