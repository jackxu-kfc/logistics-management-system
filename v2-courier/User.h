// =====================================================================
// User.h —— 普通快递用户
// 派生自 Account，目前与 Account 接口相同，role() 返回 "USER"。
// =====================================================================
#ifndef USER_H
#define USER_H

#include "Account.h"

class User : public Account {
public:
    User();
    User(const std::string& username,
         const std::string& password,
         const std::string& name,
         const std::string& phone,
         double balance,
         const std::string& address);

    // 文件存储里的角色标记。
    std::string role() const override;
};

#endif // USER_H
