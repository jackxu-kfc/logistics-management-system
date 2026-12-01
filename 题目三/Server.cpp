// =====================================================================
// Server.cpp —— 服务器端主流程
// =====================================================================
#include "Server.h"
#include "Session.h"

#include <iostream>

Server::Server(int port) : port_(port) {}

int Server::run() {
    NetInit init;
    if (!init.ok()) {
        std::cerr << "[E] Winsock 初始化失败\n";
        return 1;
    }

    store_.init("accounts.txt", "parcels.txt", "counter.txt");

    socket_t s = ::socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) {
        std::cerr << "[E] socket() 失败\n"; return 1;
    }
    int yes = 1;
    ::setsockopt(s, SOL_SOCKET, SO_REUSEADDR,
                 reinterpret_cast<const char*>(&yes), sizeof(yes));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port        = htons(port_);
    if (::bind(s, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
        std::cerr << "[E] bind 失败，端口可能被占用\n";
#ifdef _WIN32
        closesocket(s);
#else
        ::close(s);
#endif
        return 1;
    }
    if (::listen(s, 8) == SOCKET_ERROR) {
        std::cerr << "[E] listen 失败\n"; return 1;
    }
    listenSock_ = NetSocket(s);
    std::cout << "[I] 服务器已启动，监听端口 " << port_ << "（Ctrl+C 退出）\n";
    std::cout << "[I] 默认管理员账号 admin / 密码 admin123\n";

    while (true) {
        sockaddr_in cli{};
#ifdef _WIN32
        int clilen = sizeof(cli);
#else
        socklen_t clilen = sizeof(cli);
#endif
        socket_t c = ::accept(listenSock_.fd(),
                              reinterpret_cast<sockaddr*>(&cli), &clilen);
        if (c == INVALID_SOCKET) {
            std::cerr << "[W] accept 失败\n"; continue;
        }
        std::cout << "[I] 接受连接 fd=" << c << "\n";
        Session sess(NetSocket(c), &store_);
        sess.serve();
        std::cout << "[I] 连接结束\n";
    }
    return 0;
}
