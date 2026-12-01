// =====================================================================
// server_main.cpp —— 服务端进程入口
// =====================================================================
#include "Server.h"

#include <cstdlib>
#include <cstring>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main(int argc, char** argv) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    std::cout.setf(std::ios::unitbuf);
    int port = 7777;
    if (argc >= 2) port = std::atoi(argv[1]);
    Server srv(port);
    return srv.run();
}
