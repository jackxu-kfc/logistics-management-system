// =====================================================================
// Account.h
// 账户基类。把"用户名/密码/姓名/电话/余额/地址"这些被普通用户和管理员
// 共享的属性提到基类里，方便后续派生 User 和 Admin。
// 题目二会再派生出 Courier（快递员）。
// =====================================================================
#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
protected:
    std::string username_;   // 用户名（保证唯一），全局账号标识
    std::string password_;   // 登录密码
    std::string name_;       // 真实姓名
    std::string phone_;      // 联系电话
    double      balance_;    // 账户余额
    std::string address_;    // 住址（管理员可能为空）

public:
    Account();
    Account(const std::string& username,
            const std::string& password,
            const std::string& name,
            const std::string& phone,
            double balance,
            const std::string& address);
    virtual ~Account();

    // 只读访问器，全部以 const 显式标注（题目要求）。
    const std::string& getUsername() const;
    const std::string& getName()     const;
    const std::string& getPhone()    const;
    const std::string& getAddress()  const;
    double             getBalance()  const;

    // 修改类操作
    void setName(const std::string& v);
    void setPhone(const std::string& v);
    void setAddress(const std::string& v);
    void setPassword(const std::string& v);

    // 校验密码是否正确。const，因为不修改对象。
    bool checkPassword(const std::string& p) const;

    // 余额操作。返回 false 表示余额不足。
    bool deduct(double amount);
    void deposit(double amount);

    // 把账户写成单行字符串、从单行字符串解析回来。
    // 子类会在前面加上"角色标记列"。
    virtual std::string serialize() const;

    // 角色标识，由子类重写。文件存储时第一列写它。
    virtual std::string role() const = 0;
};

#endif // ACCOUNT_H
