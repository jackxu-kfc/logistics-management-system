// =====================================================================
// main.cpp —— 题目二程序入口
// =====================================================================
#include "LogisticsSystem.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    std::cout.setf(std::ios::unitbuf);
    LogisticsSystem app;
    app.run();
    return 0;
}
