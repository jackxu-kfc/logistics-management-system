// =====================================================================
// LogisticsSystem.cpp —— 题目二业务实现
// =====================================================================
#include "LogisticsSystem.h"
#include "Admin.h"
#include "BookParcel.h"
#include "Courier.h"
#include "FragileParcel.h"
#include "NormalParcel.h"
#include "User.h"
#include "Util.h"

#include <iostream>
#include <sstream>

LogisticsSystem::LogisticsSystem() {}

void LogisticsSystem::run() {
    store_.init("accounts.txt", "parcels.txt", "counter.txt");
    while (true) {
        showWelcome();
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") registerUser();
        else if (op == "2") loginByRole("USER");
        else if (op == "3") loginByRole("COURIER");
        else if (op == "4") loginByRole("ADMIN");
        else if (op == "0") { std::cout << "再见。\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::showWelcome() const {
    std::cout << "\n========== 物流管理平台（题目二） ==========\n"
              << "  1. 用户注册\n"
              << "  2. 用户登录\n"
              << "  3. 快递员登录\n"
              << "  4. 管理员登录\n"
              << "  0. 退出\n";
}

void LogisticsSystem::registerUser() {
    std::cout << "\n--- 注册新用户 ---\n";
    std::string username = Util::readLine("用户名（唯一）: ");
    if (username.empty() || Util::containsForbidden(username)) {
        std::cout << "[用户名非法]\n"; return;
    }
    if (store_.hasAccount(username)) {
        std::cout << "[用户名已存在]\n"; return;
    }
    std::string password = Util::readLine("密码: ");
    if (password.empty() || Util::containsForbidden(password)) {
        std::cout << "[密码非法]\n"; return;
    }
    std::string name    = Util::readLine("姓名: ");
    std::string phone   = Util::readLine("电话: ");
    std::string address = Util::readLine("地址: ");
    if (Util::containsForbidden(name) || Util::containsForbidden(phone) ||
        Util::containsForbidden(address)) {
        std::cout << "[输入含非法字符]\n"; return;
    }
    auto u = std::make_shared<User>(username, password, name, phone, 0.0, address);
    store_.addAccount(u);
    store_.persistAll();
    std::cout << "[注册成功]\n";
}

bool LogisticsSystem::loginByRole(const std::string& role) {
    std::string username = Util::readLine("账号: ");
    std::string password = Util::readLine("密码: ");
    auto a = store_.getAccount(username);
    if (!a || a->role() != role || !a->checkPassword(password)) {
        std::cout << "[账号或密码错误]\n"; return false;
    }
    std::cout << "[登录成功，欢迎 " << a->getName() << "]\n";
    if      (role == "USER")    userMenu(a);
    else if (role == "COURIER") courierMenu(a);
    else if (role == "ADMIN")   adminMenu(a);
    return true;
}

// -------------------- 用户菜单 --------------------
void LogisticsSystem::userMenu(std::shared_ptr<Account> u) {
    while (true) {
        std::cout << "\n--- 用户菜单 (" << u->getUsername() << ") ---\n"
                  << "  1. 查询余额      2. 充值\n"
                  << "  3. 发送快递      4. 查看待签收并签收\n"
                  << "  5. 查询我的快递  6. 修改密码\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doShowBalance(u);
        else if (op == "2") doRecharge(u);
        else if (op == "3") doSendParcel(u);
        else if (op == "4") doSignParcels(u);
        else if (op == "5") doQueryMyParcels(u);
        else if (op == "6") doChangePassword(u);
        else if (op == "0") { std::cout << "[已退出]\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::doChangePassword(std::shared_ptr<Account> u) {
    std::string oldp = Util::readLine("旧密码: ");
    if (!u->checkPassword(oldp)) { std::cout << "[旧密码错]\n"; return; }
    std::string newp = Util::readLine("新密码: ");
    if (newp.empty() || Util::containsForbidden(newp)) {
        std::cout << "[新密码非法]\n"; return;
    }
    u->setPassword(newp);
    store_.persistAll();
    std::cout << "[密码已更新]\n";
}

void LogisticsSystem::doShowBalance(std::shared_ptr<Account> u) const {
    std::cout << "当前余额：" << u->getBalance() << " 元\n";
}

void LogisticsSystem::doRecharge(std::shared_ptr<Account> u) {
    double v = Util::readDouble("充值金额(元): ");
    if (v <= 0) { std::cout << "[金额必须为正]\n"; return; }
    u->deposit(v);
    store_.persistAll();
    std::cout << "[充值成功，当前余额 " << u->getBalance() << " 元]\n";
}

void LogisticsSystem::doSendParcel(std::shared_ptr<Account> u) {
    std::string to = Util::readLine("收件用户名: ");
    auto recv = store_.getAccount(to);
    if (!recv || recv->role() != "USER") {
        std::cout << "[收件用户不存在]\n"; return;
    }
    if (to == u->getUsername()) {
        std::cout << "[不能寄给自己]\n"; return;
    }
    std::string desc = Util::readLine("物品描述: ");
    if (Util::containsForbidden(desc)) {
        std::cout << "[描述含非法字符]\n"; return;
    }

    auto p = createParcelInteractively(u->getUsername(), to, desc);
    if (!p) return;

    double price = p->getPrice();
    if (price <= 0) {
        std::cout << "[价格非法（重量/本数无效）]\n"; return;
    }
    if (u->getBalance() < price) {
        std::cout << "[余额不足，需要 " << price << " 元]\n"; return;
    }
    auto admin = store_.findAdmin();
    if (!admin) { std::cout << "[未找到管理员]\n"; return; }

    if (!u->deduct(price)) { std::cout << "[扣款失败]\n"; return; }
    admin->deposit(price);

    std::string id = store_.generateParcelId();
    // 把已生成的 id/sendTime 注入。这里通过重新构造同类型对象更直观。
    std::shared_ptr<Parcel> persisted;
    std::string now = Util::nowTimeStr();
    if (auto fp = std::dynamic_pointer_cast<FragileParcel>(p)) {
        persisted = std::make_shared<FragileParcel>(
            id, u->getUsername(), to, now, desc, fp->getWeightKg());
    } else if (auto bp = std::dynamic_pointer_cast<BookParcel>(p)) {
        persisted = std::make_shared<BookParcel>(
            id, u->getUsername(), to, now, desc, bp->getCount());
    } else if (auto np = std::dynamic_pointer_cast<NormalParcel>(p)) {
        persisted = std::make_shared<NormalParcel>(
            id, u->getUsername(), to, now, desc, np->getWeightKg());
    }
    if (!persisted) { std::cout << "[内部错误]\n"; return; }
    persisted->cachePrice(price);
    store_.addParcel(persisted);
    store_.persistAll();

    std::cout << "[发送成功，单号 " << id << "，已扣 " << price
              << " 元，状态=待揽收]\n";
}

void LogisticsSystem::doSignParcels(std::shared_ptr<Account> u) {
    std::cout << "\n--- 您的待签收快递 ---\n";
    int idx = 0;
    std::vector<std::shared_ptr<Parcel>> pending;
    for (auto& p : store_.allParcels()) {
        if (p->getReceiver() == u->getUsername() &&
            p->getStatus() == Parcel::PENDING_RECEIVE) {
            pending.push_back(p);
            std::cout << "[" << ++idx << "] " << p->getId()
                      << "  类别:" << p->category()
                      << "  来自:" << p->getSender()
                      << "  描述:" << p->getDescription() << "\n";
        }
    }
    if (pending.empty()) { std::cout << "（无）\n"; return; }
    std::cout << "输入要签收的序号（多个用空格分隔，0 取消）: ";
    std::string line; std::getline(std::cin, line);
    std::istringstream is(line);
    int n;
    bool changed = false;
    while (is >> n) {
        if (n == 0) break;
        if (n >= 1 && n <= (int)pending.size()) {
            pending[n - 1]->markSigned(Util::nowTimeStr());
            std::cout << "  已签收: " << pending[n - 1]->getId() << "\n";
            changed = true;
        } else {
            std::cout << "  序号 " << n << " 无效\n";
        }
    }
    if (changed) store_.persistAll();
}

void LogisticsSystem::doQueryMyParcels(std::shared_ptr<Account> u) const {
    std::cout << "\n--- 查询条件 ---\n"
              << "  1. 全部  2. 按发送人  3. 按收件人\n"
              << "  4. 按时间区间  5. 按单号  6. 按状态\n";
    std::string op = Util::readLine("请选择> ");
    std::string from, to, sender, receiver, id;
    int statusFilter = -1;
    if (op == "2") sender   = Util::readLine("发送人: ");
    if (op == "3") receiver = Util::readLine("收件人: ");
    if (op == "4") {
        from = Util::readLine("起始时间(可空): ");
        to   = Util::readLine("结束时间(可空): ");
    }
    if (op == "5") id = Util::readLine("单号: ");
    if (op == "6") {
        std::string s = Util::readLine("状态(0待揽收 1待签收 2已签收): ");
        statusFilter = std::atoi(s.c_str());
    }
    int count = 0;
    for (auto& p : store_.allParcels()) {
        bool mine = (p->getSender() == u->getUsername() ||
                     p->getReceiver() == u->getUsername());
        if (!mine) continue;
        bool match = false;
        if      (op == "1") match = true;
        else if (op == "2") match = (p->getSender()   == sender);
        else if (op == "3") match = (p->getReceiver() == receiver);
        else if (op == "4") match = Util::timeInRange(p->getSendTime(), from, to);
        else if (op == "5") match = (p->getId() == id);
        else if (op == "6") match = ((int)p->getStatus() == statusFilter);
        if (match) {
            std::cout << "----\n" << p->toReadable() << "\n";
            ++count;
        }
    }
    std::cout << "共 " << count << " 条结果。\n";
}

// -------------------- 快递员菜单 --------------------
void LogisticsSystem::courierMenu(std::shared_ptr<Account> c) {
    while (true) {
        std::cout << "\n--- 快递员菜单 (" << c->getUsername() << ") ---\n"
                  << "  当前账户余额: " << c->getBalance() << " 元\n"
                  << "  1. 查看分配给我的待揽收快递并揽收\n"
                  << "  2. 查询我经手的所有快递\n"
                  << "  3. 修改密码\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doPickupParcels(c);
        else if (op == "2") doQueryCourierParcels(c);
        else if (op == "3") doChangePassword(c);
        else if (op == "0") { std::cout << "[已退出]\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::doPickupParcels(std::shared_ptr<Account> c) {
    std::cout << "\n--- 分配给我的待揽收快递 ---\n";
    int idx = 0;
    std::vector<std::shared_ptr<Parcel>> pending;
    for (auto& p : store_.allParcels()) {
        if (p->getCourier() == c->getUsername() &&
            p->getStatus() == Parcel::PENDING_PICKUP) {
            pending.push_back(p);
            std::cout << "[" << ++idx << "] " << p->getId()
                      << "  类别:" << p->category()
                      << "  寄件:" << p->getSender()
                      << "  收件:" << p->getReceiver()
                      << "  费用:" << p->getCachedPrice() << "\n";
        }
    }
    if (pending.empty()) { std::cout << "（无）\n"; return; }
    std::cout << "输入要揽收的序号（多个用空格分隔，0 取消）: ";
    std::string line; std::getline(std::cin, line);
    std::istringstream is(line);
    int n;
    bool changed = false;
    auto admin = store_.findAdmin();
    while (is >> n) {
        if (n == 0) break;
        if (n >= 1 && n <= (int)pending.size()) {
            auto& p = pending[n - 1];
            // 50% 分账：从管理员账户转给快递员
            double cut = p->getCachedPrice() * 0.5;
            if (admin && admin->deduct(cut)) {
                c->deposit(cut);
            } else {
                std::cout << "  [警告] 管理员账户余额不足以支付分成 "
                          << cut << " 元，已先按 0 入账（实际生产应阻止揽收）\n";
            }
            p->markPickedUp();
            std::cout << "  已揽收: " << p->getId()
                      << "（分成 " << cut << " 元）\n";
            changed = true;
        } else {
            std::cout << "  序号 " << n << " 无效\n";
        }
    }
    if (changed) store_.persistAll();
}

void LogisticsSystem::doQueryCourierParcels(std::shared_ptr<Account> c) const {
    std::cout << "\n--- 查询条件 ---\n"
              << "  1. 全部  2. 按发件人  3. 按收件人\n"
              << "  4. 按时间区间  5. 按单号  6. 按状态\n";
    std::string op = Util::readLine("请选择> ");
    std::string from, to, sender, receiver, id;
    int statusFilter = -1;
    if (op == "2") sender   = Util::readLine("发件人: ");
    if (op == "3") receiver = Util::readLine("收件人: ");
    if (op == "4") {
        from = Util::readLine("起始时间(可空): ");
        to   = Util::readLine("结束时间(可空): ");
    }
    if (op == "5") id = Util::readLine("单号: ");
    if (op == "6") {
        std::string s = Util::readLine("状态(0待揽收 1待签收 2已签收): ");
        statusFilter = std::atoi(s.c_str());
    }
    int count = 0;
    for (auto& p : store_.allParcels()) {
        if (p->getCourier() != c->getUsername()) continue;
        bool match = false;
        if      (op == "1") match = true;
        else if (op == "2") match = (p->getSender()   == sender);
        else if (op == "3") match = (p->getReceiver() == receiver);
        else if (op == "4") match = Util::timeInRange(p->getSendTime(), from, to);
        else if (op == "5") match = (p->getId() == id);
        else if (op == "6") match = ((int)p->getStatus() == statusFilter);
        if (match) {
            std::cout << "----\n" << p->toReadable() << "\n";
            ++count;
        }
    }
    std::cout << "共 " << count << " 条结果。\n";
}

// -------------------- 管理员菜单 --------------------
void LogisticsSystem::adminMenu(std::shared_ptr<Account> a) {
    while (true) {
        std::cout << "\n--- 管理员菜单 (" << a->getUsername() << ") ---\n"
                  << "  当前账户余额: " << a->getBalance() << " 元\n"
                  << "  1. 添加快递员    2. 删除快递员\n"
                  << "  3. 查看快递员列表 4. 查看用户列表\n"
                  << "  5. 查看所有快递   6. 为待揽收快递分配快递员\n"
                  << "  7. 按条件查询快递 0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doAddCourier();
        else if (op == "2") doRemoveCourier();
        else if (op == "3") doListAllCouriers();
        else if (op == "4") doListAllUsers();
        else if (op == "5") doListAllParcels();
        else if (op == "6") doAssignCourier();
        else if (op == "7") doQueryParcelsAdmin();
        else if (op == "0") { std::cout << "[已退出]\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::doAddCourier() {
    std::string username = Util::readLine("快递员账号: ");
    if (username.empty() || Util::containsForbidden(username) ||
        store_.hasAccount(username)) {
        std::cout << "[账号非法或已存在]\n"; return;
    }
    std::string password = Util::readLine("初始密码: ");
    std::string name     = Util::readLine("姓名: ");
    std::string phone    = Util::readLine("电话: ");
    if (password.empty() || Util::containsForbidden(password) ||
        Util::containsForbidden(name) || Util::containsForbidden(phone)) {
        std::cout << "[输入非法]\n"; return;
    }
    auto c = std::make_shared<Courier>(username, password, name, phone, 0.0);
    store_.addAccount(c);
    store_.persistAll();
    std::cout << "[已添加快递员]\n";
}

void LogisticsSystem::doRemoveCourier() {
    std::string username = Util::readLine("要删除的快递员账号: ");
    auto a = store_.getAccount(username);
    if (!a || a->role() != "COURIER") {
        std::cout << "[不存在该快递员]\n"; return;
    }
    // 检查是否还有其经手的待揽收/待签收快递
    bool hasActive = false;
    for (auto& p : store_.allParcels()) {
        if (p->getCourier() == username && p->getStatus() != Parcel::SIGNED) {
            hasActive = true; break;
        }
    }
    if (hasActive) {
        std::cout << "[该快递员仍有未完成的快递任务，禁止删除]\n"; return;
    }
    store_.removeAccount(username);
    store_.persistAll();
    std::cout << "[已删除]\n";
}

void LogisticsSystem::doListAllCouriers() const {
    auto vs = store_.listAccountsByRole("COURIER");
    std::cout << "\n--- 快递员列表(" << vs.size() << ") ---\n";
    for (auto& a : vs) printAccount(a);
    std::cout << "--- 列表结束（共 " << vs.size() << " 条），按回车返回菜单 ---";
    std::string dummy; std::getline(std::cin, dummy);
}

void LogisticsSystem::doListAllUsers() const {
    auto vs = store_.listAccountsByRole("USER");
    std::cout << "\n--- 用户列表(" << vs.size() << ") ---\n";
    for (auto& a : vs) printAccount(a);
    std::cout << "--- 列表结束（共 " << vs.size() << " 条），按回车返回菜单 ---";
    std::string dummy; std::getline(std::cin, dummy);
}

void LogisticsSystem::doListAllParcels() const {
    auto& all = store_.allParcels();
    std::cout << "\n--- 全部快递(" << all.size() << ") ---\n";
    for (auto& p : all) std::cout << "----\n" << p->toReadable() << "\n";
    std::cout << "--- 列表结束（共 " << all.size() << " 条），按回车返回菜单 ---";
    std::string dummy; std::getline(std::cin, dummy);
}

void LogisticsSystem::doAssignCourier() {
    std::cout << "\n--- 待分配（待揽收且无快递员）的快递 ---\n";
    int idx = 0;
    std::vector<std::shared_ptr<Parcel>> pending;
    for (auto& p : store_.allParcels()) {
        if (p->getStatus() == Parcel::PENDING_PICKUP &&
            (p->getCourier() == "-" || p->getCourier().empty())) {
            pending.push_back(p);
            std::cout << "[" << ++idx << "] " << p->getId()
                      << "  类别:" << p->category()
                      << "  寄件:" << p->getSender()
                      << "  收件:" << p->getReceiver() << "\n";
        }
    }
    if (pending.empty()) { std::cout << "（无）\n"; return; }
    std::string s = Util::readLine("选择要分配的序号: ");
    int n = std::atoi(s.c_str());
    if (n < 1 || n > (int)pending.size()) {
        std::cout << "[序号无效]\n"; return;
    }
    std::string cu = Util::readLine("分配给哪个快递员账号: ");
    auto c = store_.getAccount(cu);
    if (!c || c->role() != "COURIER") {
        std::cout << "[快递员不存在]\n"; return;
    }
    pending[n - 1]->assignCourier(cu);
    store_.persistAll();
    std::cout << "[分配成功]\n";
}

void LogisticsSystem::doQueryParcelsAdmin() const {
    std::cout << "\n--- 查询条件 ---\n"
              << "  1. 按用户(发件或收件)  2. 按快递员  3. 按时间区间\n"
              << "  4. 按单号  5. 按状态\n";
    std::string op = Util::readLine("请选择> ");
    std::string user, courier, from, to, id;
    int statusFilter = -1;
    if (op == "1") user    = Util::readLine("用户名: ");
    if (op == "2") courier = Util::readLine("快递员账号: ");
    if (op == "3") {
        from = Util::readLine("起始时间(可空): ");
        to   = Util::readLine("结束时间(可空): ");
    }
    if (op == "4") id = Util::readLine("单号: ");
    if (op == "5") {
        std::string s = Util::readLine("状态(0待揽收 1待签收 2已签收): ");
        statusFilter = std::atoi(s.c_str());
    }
    int count = 0;
    for (auto& p : store_.allParcels()) {
        bool match = false;
        if      (op == "1") match = (p->getSender() == user || p->getReceiver() == user);
        else if (op == "2") match = (p->getCourier() == courier);
        else if (op == "3") match = Util::timeInRange(p->getSendTime(), from, to);
        else if (op == "4") match = (p->getId() == id);
        else if (op == "5") match = ((int)p->getStatus() == statusFilter);
        if (match) {
            std::cout << "----\n" << p->toReadable() << "\n";
            ++count;
        }
    }
    std::cout << "共 " << count << " 条结果。\n";
}

// -------------------- 通用 --------------------
std::shared_ptr<Parcel> LogisticsSystem::createParcelInteractively(
        const std::string& sender,
        const std::string& receiver,
        const std::string& description) const {
    std::cout << "选择快递类别：\n"
                 "  1. 易碎品（8 元/kg）\n"
                 "  2. 图书（2 元/本）\n"
                 "  3. 普通快递（5 元/kg）\n";
    std::string op = Util::readLine("请选择> ");
    if (op == "1") {
        double w = Util::readDouble("重量(kg): ");
        if (w <= 0) { std::cout << "[重量必须为正]\n"; return nullptr; }
        return std::make_shared<FragileParcel>(
            "", sender, receiver, "", description, w);
    }
    if (op == "2") {
        double cnt = Util::readDouble("本数: ");
        if (cnt <= 0) { std::cout << "[本数必须为正]\n"; return nullptr; }
        return std::make_shared<BookParcel>(
            "", sender, receiver, "", description, (int)cnt);
    }
    if (op == "3") {
        double w = Util::readDouble("重量(kg): ");
        if (w <= 0) { std::cout << "[重量必须为正]\n"; return nullptr; }
        return std::make_shared<NormalParcel>(
            "", sender, receiver, "", description, w);
    }
    std::cout << "[类别非法]\n";
    return nullptr;
}

void LogisticsSystem::printAccount(const std::shared_ptr<Account>& a) const {
    std::cout << "  账号:" << a->getUsername()
              << "  姓名:" << a->getName()
              << "  电话:" << a->getPhone()
              << "  余额:" << a->getBalance()
              << "  地址:" << a->getAddress() << "\n";
}

void LogisticsSystem::printParcel(const std::shared_ptr<Parcel>& p) const {
    std::cout << p->toReadable() << "\n";
}
