// =====================================================================
// main.cpp —— 题目一程序入口
// 作业要求"除主函数和必要友元外，不允许出现非类成员函数"，因此 main
// 内只做对象创建并调用业务类的入口方法。
// =====================================================================
#include "LogisticsSystem.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // 把 cmd 控制台改为 UTF-8，避免中文乱码
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    // 把 std::cout 设为无缓冲，每次输出立即上屏，
    // 避免"提示已发出但屏幕没显示"造成的"卡住"假象。
    std::cout.setf(std::ios::unitbuf);
    LogisticsSystem app;
    app.run();
    return 0;
}
