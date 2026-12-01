// =====================================================================
// Admin.h —— 物流公司管理员
// 不需要支持注册（题目要求），系统初始化时若无 admin 则自动创建。
// =====================================================================
#ifndef ADMIN_H
#define ADMIN_H

#include "Account.h"

class Admin : public Account {
public:
    Admin();
    Admin(const std::string& username,
          const std::string& password,
          const std::string& name,
          double balance);

    std::string role() const override;
};

#endif // ADMIN_H
