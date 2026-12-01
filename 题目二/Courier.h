// =====================================================================
// Courier.h —— 快递员
// 派生自 Account。题目二要求快递员"至少包含姓名、电话、账户余额"，
// 这些已在 Account 中定义。我们额外保留 username 作为登录账号。
// =====================================================================
#ifndef COURIER_H
#define COURIER_H

#include "Account.h"

class Courier : public Account {
public:
    Courier();
    Courier(const std::string& username,
            const std::string& password,
            const std::string& name,
            const std::string& phone,
            double balance);

    std::string role() const override;
};

#endif // COURIER_H
