// =====================================================================
// LogisticsSystem.cpp —— 题目一业务实现
// =====================================================================
#include "LogisticsSystem.h"
#include "Admin.h"
#include "User.h"
#include "Util.h"

#include <iostream>
#include <sstream>

double LogisticsSystem::parcelPrice() { return 15.0; }

LogisticsSystem::LogisticsSystem() {}

void LogisticsSystem::run() {
    store_.init("accounts.txt", "parcels.txt", "counter.txt");
    while (true) {
        showWelcome();
        std::string op = Util::readLine("请选择> ");
        if (op == "1") {
            registerUser();
        } else if (op == "2") {
            if (loginAsUser()) {
                // 流程在 userMenu 内完成
            }
        } else if (op == "3") {
            if (loginAsAdmin()) {
                // 流程在 adminMenu 内完成
            }
        } else if (op == "0") {
            std::cout << "再见。\n";
            break;
        } else {
            std::cout << "[非法选项]\n";
        }
    }
}

// -------------------------- 欢迎/注册/登录 --------------------------
void LogisticsSystem::showWelcome() const {
    std::cout << "\n========== 物流管理平台（题目一） ==========\n"
              << "  1. 用户注册\n"
              << "  2. 用户登录\n"
              << "  3. 管理员登录\n"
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
    if (Util::containsForbidden(name)  || Util::containsForbidden(phone) ||
        Util::containsForbidden(address)) {
        std::cout << "[输入含非法字符 '|' 或换行]\n"; return;
    }
    auto u = std::make_shared<User>(username, password, name, phone, 0.0, address);
    store_.addAccount(u);
    store_.persistAll();
    std::cout << "[注册成功]\n";
}

bool LogisticsSystem::loginAsUser() {
    std::string username = Util::readLine("用户名: ");
    std::string password = Util::readLine("密码: ");
    auto a = store_.getAccount(username);
    if (!a || a->role() != "USER" || !a->checkPassword(password)) {
        std::cout << "[用户名或密码错误]\n"; return false;
    }
    std::cout << "[登录成功，欢迎 " << a->getName() << "]\n";
    userMenu(a);
    return true;
}

bool LogisticsSystem::loginAsAdmin() {
    std::string username = Util::readLine("管理员账号: ");
    std::string password = Util::readLine("密码: ");
    auto a = store_.getAccount(username);
    if (!a || a->role() != "ADMIN" || !a->checkPassword(password)) {
        std::cout << "[管理员账号或密码错误]\n"; return false;
    }
    std::cout << "[登录成功]\n";
    adminMenu(a);
    return true;
}

// -------------------------- 用户菜单 --------------------------
void LogisticsSystem::userMenu(std::shared_ptr<Account> u) {
    while (true) {
        std::cout << "\n--- 用户主菜单 (" << u->getUsername() << ") ---\n"
                  << "  1. 查询余额\n"
                  << "  2. 充值\n"
                  << "  3. 发送快递\n"
                  << "  4. 查看待签收快递并签收\n"
                  << "  5. 查询我的所有快递\n"
                  << "  6. 修改密码\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doShowBalance(u);
        else if (op == "2") doRecharge(u);
        else if (op == "3") doSendParcel(u);
        else if (op == "4") doSignParcels(u);
        else if (op == "5") doQueryMyParcels(u);
        else if (op == "6") doChangePassword(u);
        else if (op == "0") { std::cout << "[已退出登录]\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::doChangePassword(std::shared_ptr<Account> u) {
    std::string oldp = Util::readLine("旧密码: ");
    if (!u->checkPassword(oldp)) { std::cout << "[旧密码不正确]\n"; return; }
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
    if (u->getBalance() < parcelPrice()) {
        std::cout << "[余额不足，需要 " << parcelPrice() << " 元]\n"; return;
    }
    auto admin = store_.findAdmin();
    if (!admin) { std::cout << "[系统错误：未找到管理员账号]\n"; return; }

    if (!u->deduct(parcelPrice())) {
        std::cout << "[扣款失败]\n"; return;
    }
    admin->deposit(parcelPrice());

    std::string id = store_.generateParcelId();
    auto p = std::make_shared<Parcel>(
        id, u->getUsername(), to, Util::nowTimeStr(), desc, parcelPrice());
    store_.addParcel(p);
    store_.persistAll();

    std::cout << "[发送成功，单号 " << id << "，已扣款 "
              << parcelPrice() << " 元]\n";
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
                      << "  来自: " << p->getSender()
                      << "  描述: " << p->getDescription() << "\n";
        }
    }
    if (pending.empty()) {
        std::cout << "（暂无待签收快递）\n";
        std::cout << "--- 按回车返回菜单 ---";
        std::string dummy; std::getline(std::cin, dummy);
        return;
    }
    std::cout << "输入要签收的序号（多个用空格分隔，0 取消）：" << std::endl;
    std::cout << "> " << std::flush;
    std::string line; std::getline(std::cin, line);
    std::istringstream is(line);
    int n;
    bool changed = false;
    while (is >> n) {
        if (n == 0) break;
        if (n >= 1 && n <= static_cast<int>(pending.size())) {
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
              << "  1. 全部（发出+收到）\n"
              << "  2. 仅按发送人 username\n"
              << "  3. 仅按收件人 username\n"
              << "  4. 按时间区间\n"
              << "  5. 按快递单号\n";
    std::string op = Util::readLine("请选择> ");
    std::string from, to, sender, receiver, id;
    if (op == "2") sender   = Util::readLine("发送人: ");
    if (op == "3") receiver = Util::readLine("收件人: ");
    if (op == "4") {
        from = Util::readLine("起始时间(YYYY-MM-DD HH:MM:SS，可空): ");
        to   = Util::readLine("结束时间(同上，可空): ");
    }
    if (op == "5") id = Util::readLine("单号: ");

    int count = 0;
    for (auto& p : store_.allParcels()) {
        bool mine = (p->getSender() == u->getUsername() ||
                     p->getReceiver() == u->getUsername());
        if (!mine) continue;
        bool match = false;
        if (op == "1") match = true;
        else if (op == "2") match = (p->getSender()   == sender);
        else if (op == "3") match = (p->getReceiver() == receiver);
        else if (op == "4") match = Util::timeInRange(p->getSendTime(), from, to);
        else if (op == "5") match = (p->getId() == id);
        if (match) {
            std::cout << "----\n" << p->toReadable() << "\n";
            ++count;
        }
    }
    std::cout << "共 " << count << " 条结果。\n";
}

// -------------------------- 管理员菜单 --------------------------
void LogisticsSystem::adminMenu(std::shared_ptr<Account> a) {
    while (true) {
        std::cout << "\n--- 管理员主菜单 (" << a->getUsername() << ") ---\n"
                  << "  当前账户余额: " << a->getBalance() << " 元\n"
                  << "  1. 查看所有用户\n"
                  << "  2. 查看所有快递\n"
                  << "  3. 按条件查询快递\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doListAllUsers();
        else if (op == "2") doListAllParcels();
        else if (op == "3") doQueryParcels();
        else if (op == "0") { std::cout << "[已退出登录]\n"; break; }
        else std::cout << "[非法选项]\n";
    }
}

void LogisticsSystem::doListAllUsers() const {
    auto users = store_.listAccountsByRole("USER");
    std::cout << "\n--- 全部用户(" << users.size() << ") ---\n";
    for (auto& u : users) printAccount(u);
    std::cout << "--- 列表结束（共 " << users.size() << " 条），按回车返回菜单 ---";
    std::string dummy; std::getline(std::cin, dummy);
}

void LogisticsSystem::doListAllParcels() const {
    auto& all = store_.allParcels();
    std::cout << "\n--- 全部快递(" << all.size() << ") ---\n";
    for (auto& p : all) {
        std::cout << "----\n" << p->toReadable() << "\n";
    }
    std::cout << "--- 列表结束（共 " << all.size() << " 条），按回车返回菜单 ---";
    std::string dummy; std::getline(std::cin, dummy);
}

void LogisticsSystem::doQueryParcels() const {
    std::cout << "\n--- 查询条件 ---\n"
              << "  1. 按用户名（参与发送或接收）\n"
              << "  2. 按时间区间\n"
              << "  3. 按快递单号\n";
    std::string op = Util::readLine("请选择> ");
    std::string user, from, to, id;
    if (op == "1") user = Util::readLine("用户名: ");
    if (op == "2") {
        from = Util::readLine("起始时间(YYYY-MM-DD HH:MM:SS，可空): ");
        to   = Util::readLine("结束时间(同上，可空): ");
    }
    if (op == "3") id = Util::readLine("单号: ");

    int count = 0;
    for (auto& p : store_.allParcels()) {
        bool match = false;
        if      (op == "1") match = (p->getSender() == user || p->getReceiver() == user);
        else if (op == "2") match = Util::timeInRange(p->getSendTime(), from, to);
        else if (op == "3") match = (p->getId() == id);
        if (match) {
            std::cout << "----\n" << p->toReadable() << "\n";
            ++count;
        }
    }
    std::cout << "共 " << count << " 条结果。\n";
}

// -------------------------- 打印工具 --------------------------
void LogisticsSystem::printAccount(const std::shared_ptr<Account>& a) const {
    std::cout << "  用户名: " << a->getUsername()
              << "  姓名: "   << a->getName()
              << "  电话: "   << a->getPhone()
              << "  余额: "   << a->getBalance()
              << "  地址: "   << a->getAddress() << "\n";
}

void LogisticsSystem::printParcel(const std::shared_ptr<Parcel>& p) const {
    std::cout << p->toReadable() << "\n";
}
