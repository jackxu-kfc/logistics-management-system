// =====================================================================
// Util.cpp  —— 工具类的实现
// =====================================================================
#include "Util.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <sstream>

std::vector<std::string> Util::split(const std::string& s, char delim) {
    std::vector<std::string> out;
    std::string cur;
    for (char c : s) {
        if (c == delim) {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    out.push_back(cur);
    return out;
}

std::string Util::join(const std::vector<std::string>& v, char delim) {
    std::string out;
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) out.push_back(delim);
        out += v[i];
    }
    return out;
}

std::string Util::trim(const std::string& s) {
    size_t b = 0;
    size_t e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

std::string Util::nowTimeStr() {
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm);
    return std::string(buf);
}

bool Util::containsForbidden(const std::string& s) {
    for (char c : s) {
        if (c == '|' || c == '\n' || c == '\r') return true;
    }
    return false;
}

double Util::parseDouble(const std::string& s, double def) {
    try {
        size_t idx = 0;
        double v = std::stod(s, &idx);
        return v;
    } catch (...) {
        return def;
    }
}

std::string Util::readLine(const std::string& prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        if (std::cin.eof()) {
            std::cout << "\n[输入结束，程序退出]\n";
            std::exit(0);
        }
        std::cin.clear();
        return "";
    }
    return trim(line);
}

double Util::readDouble(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        try {
            size_t idx = 0;
            double v = std::stod(line, &idx);
            return v;
        } catch (...) {
            std::cout << "[输入非法，请重新输入数字]\n";
        }
    }
}

void Util::pause() {
    std::cout << "[按回车继续]";
    std::string dummy;
    std::getline(std::cin, dummy);
}

bool Util::timeInRange(const std::string& t,
                       const std::string& from,
                       const std::string& to) {
    if (!from.empty() && t < from) return false;
    if (!to.empty()   && t > to)   return false;
    return true;
}
