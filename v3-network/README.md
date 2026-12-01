# 题目三：物流管理平台（网络版，C/S）

CS 结构。客户端与服务器是两个独立进程，通过 TCP socket 通信，使用自定义文本协议。

## 编译

服务端：

```bash
g++ -std=c++17 -O2 -o server.exe \
    server_main.cpp Server.cpp Session.cpp Net.cpp \
    Util.cpp Account.cpp User.cpp Admin.cpp Courier.cpp \
    Parcel.cpp FragileParcel.cpp BookParcel.cpp NormalParcel.cpp DataStore.cpp \
    -lws2_32
```

客户端：

```bash
g++ -std=c++17 -O2 -o client.exe \
    client_main.cpp Client.cpp Net.cpp \
    Util.cpp \
    -lws2_32
```

> Linux/macOS 不需要 `-lws2_32`。

## 运行

```bash
# 终端 1：启动服务端，默认端口 7777
./server.exe 7777

# 终端 2/3/4：启动客户端，可同时多个
./client.exe 127.0.0.1 7777
```

服务端首次运行会自动生成默认管理员 `admin / admin123` 与文件 `accounts.txt`、`parcels.txt`、`counter.txt`。

## 协议

请求/响应均为以 `\n` 结尾的一行；行内字段用 `|` 分隔。

| 命令                              | 含义                       | 响应             |
| --------------------------------- | -------------------------- | ---------------- |
| `LOGIN\|role\|user\|password`     | 登录（role=USER/COURIER/ADMIN） | OK\|消息         |
| `SEND\|to\|cat\|amount\|desc`     | 用户发送快递（cat=FRAGILE/BOOK/NORMAL） | OK\|id\|price |
| `LIST_TO_SIGN`                    | 查看自己的待签收            | OK + N 行 + END  |
| `SIGN\|id`                        | 签收                        | OK               |
| `LIST_PENDING_PICKUP`             | 管理员查待分配              | OK + N 行 + END  |
| `ASSIGN\|id\|courier`             | 管理员分配快递员            | OK               |
| `PICKUP\|id`                      | 快递员揽收                  | OK\|分成金额     |
| `LOGOUT`                          | 退出登录                    | OK               |
| `QUIT`                            | 关闭连接                    | OK               |

错误统一为 `ERR|消息`。
