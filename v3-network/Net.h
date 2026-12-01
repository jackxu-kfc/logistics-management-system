// =====================================================================
// Net.h —— 网络通信底层封装
// 把 winsock2 的初始化、套接字读写都封装成 NetSocket 类，对外只暴露
// "按行收发"这样高层语义。
//
// 协议（文本，每行 '\n' 结尾）：
//   请求：CMD|ARG1|ARG2|...
//   单行响应：OK[|data] 或 ERR|message
//   多行响应：OK[|header]，随后 0..N 行数据行，最后一行为 END
//
// 设计原因：
//   · 题目要求 "采用 socket，不能使用 rpc 框架"，因此自定义协议。
//   · 选择 '|' 作为字段分隔符，是因为业务字段不包含该字符（注册时已校验）。
//   · 行式协议易于在缺少调试工具时手动打字测试。
// =====================================================================
#ifndef NET_H
#define NET_H

#ifdef _WIN32
#  include <winsock2.h>
#  include <ws2tcpip.h>
   typedef SOCKET socket_t;
#else
#  include <sys/socket.h>
#  include <arpa/inet.h>
#  include <unistd.h>
   typedef int socket_t;
#  define INVALID_SOCKET (-1)
#  define SOCKET_ERROR   (-1)
#endif

#include <string>

class NetSocket {
private:
    socket_t   fd_;
    std::string rxbuf_;       // 已接收但未消费的字节，用于"按行"切分

public:
    NetSocket();
    explicit NetSocket(socket_t fd);
    ~NetSocket();

    // 不允许拷贝（双重 close 隐患）
    NetSocket(const NetSocket&) = delete;
    NetSocket& operator=(const NetSocket&) = delete;

    // 仅允许移动
    NetSocket(NetSocket&& other) noexcept;
    NetSocket& operator=(NetSocket&& other) noexcept;

    // 关闭并复位
    void closeIt();

    // 是否有效
    bool valid() const;

    // 取底层 fd（仅用于内部）
    socket_t fd() const;

    // 发送一行（自动追加 '\n'）。返回是否完整发送。
    bool sendLine(const std::string& line);

    // 阻塞接收一行（不含 '\n'）。返回 false 表示对端关闭/出错。
    bool recvLine(std::string& out);
};

class NetInit {
public:
    NetInit();           // WSAStartup
    ~NetInit();          // WSACleanup
    bool ok() const;
private:
    bool ok_;
};

#endif // NET_H
