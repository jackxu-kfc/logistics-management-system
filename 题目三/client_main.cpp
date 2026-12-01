// =====================================================================
// client_main.cpp —— 客户端进程入口
// =====================================================================
#include "Client.h"

#include <cstdlib>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    std::cout.setf(std::ios::unitbuf);
    std::string ip = "127.0.0.1";
    int port = 7777;
    if (argc >= 2) ip   = argv[1];
    if (argc >= 3) port = std::atoi(argv[2]);

    NetInit init;
    if (!init.ok()) {
        std::cerr << "[E] Winsock 初始化失败\n";
        return 1;
    }
    Client cli;
    if (!cli.connect(ip, port)) {
        std::cerr << "[E] 无法连接 " << ip << ":" << port << "\n";
        return 1;
    }
    return cli.run();
}
