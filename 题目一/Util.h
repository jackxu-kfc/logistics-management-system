// =====================================================================
// Util.h
// 工具类。封装字符串分割、时间获取、单号生成等所有跨类使用的辅助操作。
// 因作业要求"除主函数和必要友元外不允许出现非类成员函数"，所有工具函数
// 一律以 Util 类的静态成员形式给出。
// =====================================================================
#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>

class Util {
public:
    // 按指定分隔符切分字符串，返回字段向量。空串也会被保留为一个空字段。
    static std::vector<std::string> split(const std::string& s, char delim);

    // 用指定分隔符把字段拼接为一行。
    static std::string join(const std::vector<std::string>& v, char delim);

    // 去掉首尾空白字符。
    static std::string trim(const std::string& s);

    // 获取当前本地时间，格式 "YYYY-MM-DD HH:MM:SS"。用于寄件时间/签收时间。
    static std::string nowTimeStr();

    // 字段是否包含禁止字符（'|' 或换行）。这些字符是行内分隔符，必须拒绝。
    static bool containsForbidden(const std::string& s);

    // 安全地把字符串解析为浮点数；失败返回 def。
    static double parseDouble(const std::string& s, double def = 0.0);

    // 提示用户输入一行。处理回车/Trim。
    static std::string readLine(const std::string& prompt);

    // 提示用户输入并解析为浮点数；输入非法则提示重试。
    static double readDouble(const std::string& prompt);

    // 控制台暂停，等用户回车。
    static void pause();

    // 简单地比较两个时间字符串（按字典序，因格式固定可直接比较）。
    static bool timeInRange(const std::string& t,
                            const std::string& from,
                            const std::string& to);
};

#endif // UTIL_H
