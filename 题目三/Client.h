// =====================================================================
// Client.h —— 客户端业务封装
// 把"连接服务器、登录、按菜单调用 RPC"全部包到 Client 类，避免出现非
// 类成员函数。
// =====================================================================
#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <vector>

#include "Net.h"

class Client {
private:
    NetSocket   sock_;
    std::string role_;       // 已登录角色：USER/COURIER/ADMIN
    std::string username_;

    // 把一行命令发到服务端，并取一行（OK|... 或 ERR|...）回来。
    // 返回 true 表示 OK；err 用于出错时附带消息。
    bool callSingle(const std::string& cmd, std::string* okData = nullptr,
                    std::string* err = nullptr);

    // 多行：发送一行命令，再读 OK/ERR；若 OK，则一直读直到 "END"。
    bool callMulti(const std::string& cmd, std::vector<std::string>& rows,
                   std::string* err = nullptr);

    // 主菜单的子流程
    void mainLoop();
    void userMenu();
    void courierMenu();
    void adminMenu();

    // 各业务流程
    void doSend();
    void doListToSign();
    void doSign();
    void doListPendingPickupAndAssign();
    void doPickup();

public:
    Client();

    // 连接 ip:port，连接失败则返回 false。
    bool connect(const std::string& ip, int port);

    // 入口（包含登录），登录失败回到登录菜单。
    int run();
};

#endif // CLIENT_H
