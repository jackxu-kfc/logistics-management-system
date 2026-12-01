# 物流管理平台

一个模拟快递公司业务的物流管理系统，分三个阶段从单机版逐步演进到网络版。

## 版本演进

| 版本 | 目录 | 能力 |
|---|---|---|
| v1 · 单机版 | `v1-standalone/` | 用户/管理员双角色，注册登录、寄件签收、用户管理 |
| v2 · 快递员版 | `v2-courier/` | 新增快递员角色，多态计费（易碎品/图书/普通快递） |
| v3 · 网络版 | `v3-network/` | C/S 架构，TCP Socket，多客户端并发 |

## 技术要点

- **面向对象设计**：两个继承体系
  - `Account` 抽象基类 → `User` / `Admin` / `Courier`
  - `Parcel` 抽象基类 → `FragileParcel` / `BookParcel` / `NormalParcel`
- **运行时多态**：虚函数 `getPrice()` 实现多态计费（易碎品 8 元/kg、图书 2 元/本、普通 5 元/kg）
- **网络编程**：TCP Socket，服务端监听 7777 端口，多客户端并发
- **跨平台封装**：`Net.cpp/.h` 统一封装 Windows Winsock 与 Linux Berkeley socket
- **持久化**：文本文件存储，自定义文本协议（字段用 `|` 分隔、`\n` 分行）
- **分层架构**：界面层 / 业务层 / 数据层 / 实体层

## 目录结构

```
├── v1-standalone/    # 单机版
├── v2-courier/       # 快递员 + 多态计费
├── v3-network/       # 网络版（C/S 架构）
│   ├── server_main.cpp
│   ├── client_main.cpp
│   └── Net.cpp/.h    # 跨平台 Socket 封装
└── README.md
```

## 构建与运行

使用 Visual Studio 或任意 C++ 编译器，将对应版本目录下的 `.cpp` 文件加入工程编译。

- **v1 / v2**：编译 `main.cpp`，运行后为命令行菜单交互
- **v3**：先编译运行 `server_main.cpp`（服务端，监听 7777 端口），再编译运行 `client_main.cpp`（客户端）

## 许可证

MIT
