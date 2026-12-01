// =====================================================================
// Net.cpp —— 网络通信底层实现（Windows 优先；同时兼容 POSIX）
// =====================================================================
#include "Net.h"

#include <cstring>
#include <utility>

#ifdef _WIN32
#  pragma comment(lib, "Ws2_32.lib")
static int g_initCount = 0;
#endif

// ---------------- NetInit ----------------
NetInit::NetInit() : ok_(false) {
#ifdef _WIN32
    if (g_initCount == 0) {
        WSADATA d;
        if (WSAStartup(MAKEWORD(2, 2), &d) == 0) ok_ = true;
    } else {
        ok_ = true;
    }
    if (ok_) ++g_initCount;
#else
    ok_ = true;
#endif
}

NetInit::~NetInit() {
#ifdef _WIN32
    if (ok_) {
        --g_initCount;
        if (g_initCount == 0) WSACleanup();
    }
#endif
}

bool NetInit::ok() const { return ok_; }

// ---------------- NetSocket ----------------
NetSocket::NetSocket() : fd_(INVALID_SOCKET) {}
NetSocket::NetSocket(socket_t fd) : fd_(fd) {}

NetSocket::~NetSocket() { closeIt(); }

NetSocket::NetSocket(NetSocket&& other) noexcept
    : fd_(other.fd_), rxbuf_(std::move(other.rxbuf_)) {
    other.fd_ = INVALID_SOCKET;
}

NetSocket& NetSocket::operator=(NetSocket&& other) noexcept {
    if (this != &other) {
        closeIt();
        fd_       = other.fd_;
        rxbuf_    = std::move(other.rxbuf_);
        other.fd_ = INVALID_SOCKET;
    }
    return *this;
}

void NetSocket::closeIt() {
    if (fd_ != INVALID_SOCKET) {
#ifdef _WIN32
        closesocket(fd_);
#else
        ::close(fd_);
#endif
        fd_ = INVALID_SOCKET;
    }
}

bool NetSocket::valid() const { return fd_ != INVALID_SOCKET; }

socket_t NetSocket::fd() const { return fd_; }

bool NetSocket::sendLine(const std::string& line) {
    std::string buf = line;
    buf.push_back('\n');
    size_t total = 0;
    while (total < buf.size()) {
        int n = ::send(fd_, buf.data() + total,
                       static_cast<int>(buf.size() - total), 0);
        if (n <= 0) return false;
        total += static_cast<size_t>(n);
    }
    return true;
}

bool NetSocket::recvLine(std::string& out) {
    while (true) {
        // 已缓存了完整的一行？
        size_t pos = rxbuf_.find('\n');
        if (pos != std::string::npos) {
            out = rxbuf_.substr(0, pos);
            // 兼容 "\r\n"
            if (!out.empty() && out.back() == '\r') out.pop_back();
            rxbuf_.erase(0, pos + 1);
            return true;
        }
        char tmp[1024];
        int n = ::recv(fd_, tmp, sizeof(tmp), 0);
        if (n <= 0) return false;
        rxbuf_.append(tmp, tmp + n);
    }
}
