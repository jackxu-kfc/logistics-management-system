// =====================================================================
// Session.h —— 服务端针对一个 socket 连接的会话处理器
// 负责：解析客户端发来的命令、调用 DataStore 完成业务、把结果回传。
//
// 设计要点：
//   · 每个 Session 持有一个会话内的"已登录身份" curUser_/curRole_。
//   · 会话退出时自动断开 socket。
//   · DataStore 由所有 Session 共享，且通过指针注入。
//   · 因 socket I/O 涉及双向数据流，且为节制实现，本程序使用单线程
//     "顺序服务"模型：accept 后串行处理一个会话直到客户端断开，再接下
//     一个连接。这个简化在课堂作业范围内足以演示 CS 通信。
//
// 协议命令清单（详见 README）：
//   LOGIN <role> <username> <password>
//   SEND  <to> <category> <amount> <description>
//   LIST_PENDING_PICKUP
//   ASSIGN <parcelId> <courier>
//   PICKUP <parcelId>
//   LIST_TO_SIGN
//   SIGN <parcelId>
//   LOGOUT
//   QUIT
// 响应：
//   OK                    无数据
//   OK|<row>              一行数据
//   多行数据：
//     OK
//     <row1>
//     <row2>
//     END
//   ERR|<message>
// =====================================================================
#ifndef SESSION_H
#define SESSION_H

#include <memory>
#include <string>

#include "DataStore.h"
#include "Net.h"

class Session {
private:
    NetSocket  sock_;
    DataStore* store_;
    std::shared_ptr<Account> curUser_;  // 已登录账户；未登录为空
    std::string curRole_;               // 已登录角色，便于权限判断

    // 单条命令分发器
    void handle(const std::string& cmd);
    // 各命令具体实现
    void cmdLogin(const std::vector<std::string>& v);
    void cmdSend(const std::vector<std::string>& v);
    void cmdListPendingPickup();
    void cmdAssign(const std::vector<std::string>& v);
    void cmdPickup(const std::vector<std::string>& v);
    void cmdListToSign();
    void cmdSign(const std::vector<std::string>& v);
    void cmdLogout();

    // 应答辅助
    void replyOk();
    void replyOkLine(const std::string& data);
    void replyErr(const std::string& msg);
    void beginMulti();
    void writeRow(const std::string& row);
    void endMulti();

    // 把一行 Parcel 紧凑序列化（用于 LIST_* 响应）
    std::string parcelToRow(const std::shared_ptr<Parcel>& p) const;

    // 校验是否登录 / 是否为指定角色
    bool requireLogin();
    bool requireRole(const std::string& role);

public:
    Session(NetSocket sock, DataStore* store);

    // 主循环：读一行命令，处理，再读下一行；客户端断开则返回。
    void serve();
};

#endif // SESSION_H
