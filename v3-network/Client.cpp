// =====================================================================
// Client.cpp —— 客户端业务实现
// =====================================================================
#include "Client.h"

#include "Util.h"

#include <cstring>
#include <iostream>
#include <sstream>

Client::Client() {}

bool Client::connect(const std::string& ip, int port) {
    socket_t s = ::socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) return false;
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(port);
#ifdef _WIN32
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
#else
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);
#endif
    if (::connect(s, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
#ifdef _WIN32
        closesocket(s);
#else
        ::close(s);
#endif
        return false;
    }
    sock_ = NetSocket(s);
    return true;
}

bool Client::callSingle(const std::string& cmd, std::string* okData,
                        std::string* err) {
    if (!sock_.sendLine(cmd)) {
        if (err) *err = "发送失败";
        return false;
    }
    std::string line;
    if (!sock_.recvLine(line)) {
        if (err) *err = "服务端断开";
        return false;
    }
    auto v = Util::split(line, '|');
    if (!v.empty() && v[0] == "OK") {
        if (okData && v.size() >= 2) {
            *okData = line.substr(3); // 跳过 "OK|"
        }
        return true;
    }
    if (err) {
        *err = (v.size() >= 2 ? v[1] : "未知错误");
    }
    return false;
}

bool Client::callMulti(const std::string& cmd, std::vector<std::string>& rows,
                       std::string* err) {
    if (!sock_.sendLine(cmd)) { if (err) *err = "发送失败"; return false; }
    std::string line;
    if (!sock_.recvLine(line)) { if (err) *err = "服务端断开"; return false; }
    auto v = Util::split(line, '|');
    if (v.empty() || v[0] != "OK") {
        if (err) *err = (v.size() >= 2 ? v[1] : "未知错误");
        return false;
    }
    rows.clear();
    while (sock_.recvLine(line)) {
        if (line == "END") return true;
        rows.push_back(line);
    }
    if (err) *err = "服务端断开";
    return false;
}

int Client::run() {
    while (true) {
        std::cout << "\n========== 物流平台 网络版客户端 ==========\n"
                  << "  1. 用户登录\n"
                  << "  2. 快递员登录\n"
                  << "  3. 管理员登录\n"
                  << "  0. 退出\n";
        std::string op = Util::readLine("请选择> ");
        std::string role;
        if      (op == "1") role = "USER";
        else if (op == "2") role = "COURIER";
        else if (op == "3") role = "ADMIN";
        else if (op == "0") return 0;
        else { std::cout << "[非法选项]\n"; continue; }

        std::string un = Util::readLine("账号: ");
        std::string pw = Util::readLine("密码: ");
        std::string okData, err;
        if (!callSingle("LOGIN|" + role + "|" + un + "|" + pw, &okData, &err)) {
            std::cout << "[登录失败] " << err << "\n";
            continue;
        }
        std::cout << "[" << okData << "]\n";
        role_     = role;
        username_ = un;
        mainLoop();
        // 登出后回到顶层菜单
    }
}

void Client::mainLoop() {
    if      (role_ == "USER")    userMenu();
    else if (role_ == "COURIER") courierMenu();
    else if (role_ == "ADMIN")   adminMenu();
    // 退出后清理状态
    std::string err;
    callSingle("LOGOUT", nullptr, &err);
    role_.clear();
    username_.clear();
}

void Client::userMenu() {
    while (true) {
        std::cout << "\n--- 用户菜单 (" << username_ << ") ---\n"
                  << "  1. 发送快递\n"
                  << "  2. 查看待签收并签收\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doSend();
        else if (op == "2") { doListToSign(); doSign(); }
        else if (op == "0") return;
        else std::cout << "[非法选项]\n";
    }
}

void Client::courierMenu() {
    while (true) {
        std::cout << "\n--- 快递员菜单 (" << username_ << ") ---\n"
                  << "  1. 揽收快递\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doPickup();
        else if (op == "0") return;
        else std::cout << "[非法选项]\n";
    }
}

void Client::adminMenu() {
    while (true) {
        std::cout << "\n--- 管理员菜单 (" << username_ << ") ---\n"
                  << "  1. 查看待分配快递并分配快递员\n"
                  << "  0. 退出登录\n";
        std::string op = Util::readLine("请选择> ");
        if      (op == "1") doListPendingPickupAndAssign();
        else if (op == "0") return;
        else std::cout << "[非法选项]\n";
    }
}

void Client::doSend() {
    std::string to = Util::readLine("收件用户: ");
    std::cout << "类别：1.FRAGILE(8/kg) 2.BOOK(2/本) 3.NORMAL(5/kg)\n";
    std::string c = Util::readLine("请选择> ");
    std::string cat;
    if      (c == "1") cat = "FRAGILE";
    else if (c == "2") cat = "BOOK";
    else if (c == "3") cat = "NORMAL";
    else { std::cout << "[类别非法]\n"; return; }
    std::string label = (cat == "BOOK" ? "本数: " : "重量(kg): ");
    double amount = Util::readDouble(label);
    std::string desc = Util::readLine("物品描述: ");

    std::ostringstream os;
    os << "SEND|" << to << "|" << cat << "|" << amount << "|" << desc;
    std::string okData, err;
    if (!callSingle(os.str(), &okData, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "[发送成功，单号|金额=" << okData << "]\n";
}

void Client::doListToSign() {
    std::vector<std::string> rows;
    std::string err;
    if (!callMulti("LIST_TO_SIGN", rows, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "--- 待签收 (" << rows.size() << ") ---\n";
    for (auto& r : rows) std::cout << "  " << r << "\n";
}

void Client::doSign() {
    std::string id = Util::readLine("要签收的单号(空跳过): ");
    if (id.empty()) return;
    std::string err;
    if (!callSingle("SIGN|" + id, nullptr, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "[签收成功]\n";
}

void Client::doListPendingPickupAndAssign() {
    std::vector<std::string> rows;
    std::string err;
    if (!callMulti("LIST_PENDING_PICKUP", rows, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "--- 待分配快递 (" << rows.size() << ") ---\n";
    for (auto& r : rows) std::cout << "  " << r << "\n";
    if (rows.empty()) return;
    std::string id = Util::readLine("分配哪个单号(空跳过): ");
    if (id.empty()) return;
    std::string cu = Util::readLine("分配给哪个快递员账号: ");
    if (!callSingle("ASSIGN|" + id + "|" + cu, nullptr, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "[分配成功]\n";
}

void Client::doPickup() {
    std::string id = Util::readLine("要揽收的单号: ");
    std::string okData, err;
    if (!callSingle("PICKUP|" + id, &okData, &err)) {
        std::cout << "[失败] " << err << "\n"; return;
    }
    std::cout << "[揽收成功，分成=" << okData << "]\n";
}
