// =====================================================================
// LogisticsSystem.h —— 业务总入口（题目一）
// 把所有"业务流程"封装成成员函数，以满足"除主函数与必要友元外，不得有
// 任何非类成员函数"的要求。
//
// 该类负责：
//   · 注册/登录
//   · 用户菜单（充值、查询、发送、接收、修改密码）
//   · 管理员菜单（查看用户、查看快递、按条件查询）
//   · 文件持久化的统一调度
// =====================================================================
#ifndef LOGISTICSSYSTEM_H
#define LOGISTICSSYSTEM_H

#include <memory>
#include <string>

#include "DataStore.h"

class LogisticsSystem {
private:
    DataStore store_;
    // 题目一固定单价（封装成静态成员函数，避免某些旧版 GCC 对类静态
    // 浮点常量定义产生 ICE 的问题）。
    static double parcelPrice();

    // ---- 内部子流程，全部声明为类成员，避免普通函数 ----
    void showWelcome() const;
    void registerUser();
    bool loginAsUser();
    bool loginAsAdmin();

    // 用户菜单及子操作
    void userMenu(std::shared_ptr<Account> u);
    void doChangePassword(std::shared_ptr<Account> u);
    void doShowBalance(std::shared_ptr<Account> u) const;
    void doRecharge(std::shared_ptr<Account> u);
    void doSendParcel(std::shared_ptr<Account> u);
    void doSignParcels(std::shared_ptr<Account> u);
    void doQueryMyParcels(std::shared_ptr<Account> u) const;

    // 管理员菜单及子操作
    void adminMenu(std::shared_ptr<Account> a);
    void doListAllUsers() const;
    void doListAllParcels() const;
    void doQueryParcels() const;

    // 通用打印工具
    void printAccount(const std::shared_ptr<Account>& a) const;
    void printParcel (const std::shared_ptr<Parcel>&  p) const;

public:
    LogisticsSystem();

    // 程序入口：初始化数据并进入主循环。
    void run();
};

#endif // LOGISTICSSYSTEM_H
