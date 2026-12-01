// =====================================================================
// Server.h —— 监听并接受连接，调度 Session 处理
// =====================================================================
#ifndef SERVER_H
#define SERVER_H

#include <string>

#include "DataStore.h"
#include "Net.h"

class Server {
private:
    DataStore   store_;
    NetSocket   listenSock_;
    int         port_;

public:
    explicit Server(int port);

    // 启动监听并进入接受循环。返回时表示已停止。
    int run();
};

#endif // SERVER_H
