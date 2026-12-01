# 物流管理平台（C++ 面向对象课程设计）

一个模拟快递公司业务的物流管理系统，分三个阶段从单机版逐步升级到网络版。

## 三个阶段

| 阶段 | 目录 | 内容 |
|---|---|---|
| 题目一 | `题目一/` | 单机版：用户/管理员，物流业务 + 用户管理 |
| 题目二 | `题目二/` | 加快递员角色 + 多态计费（易碎品/图书/普通快递） |
| 题目三 | `题目三/` | 网络版：C/S 架构，TCP Socket，支持多客户端并发 |

## 技术要点

- **面向对象设计**：两个继承体系
  - `Account` 抽象基类 → `User` / `Admin` / `Courier`
  - `Parcel` 抽象基类 → `FragileParcel` / `BookParcel` / `NormalParcel`
- **运行时多态**：虚函数 `getPrice()` 实现多态计费（易碎品 8 元/kg、图书 2 元/本、普通 5 元/kg）
- **网络编程**：TCP Socket，服务端监听 7777 端口，支持多客户端并发
- **持久化**：文本文件存储，自定义文本协议（字段用 `|` 分隔、`\n` 分行）
- **分层架构**：界面层 / 业务层 / 数据层 / 实体层

## 目录结构

```
├── 题目一/           # 单机版
│   ├── main.cpp
│   ├── Account.cpp/.h
│   ├── User.cpp/.h
│   ├── Admin.cpp/.h
│   ├── Parcel.cpp/.h
│   ├── DataStore.cpp/.h
│   ├── LogisticsSystem.cpp/.h
│   └── Util.cpp/.h
├── 题目二/           # 加快递员 + 多态计费
├── 题目三/           # 网络版（C/S 架构）
│   ├── server_main.cpp
│   ├── client_main.cpp
│   ├── Server.cpp/.h
│   ├── Client.cpp/.h
│   ├── Session.cpp/.h
│   └── Net.cpp/.h    # 跨平台 Socket 封装
└── README.md
```

## 构建与运行

使用 Visual Studio 或任意 C++ 编译器，将对应题目的 `.cpp` 文件加入工程编译即可。

- 题目一/题目二：运行后为命令行菜单交互
- 题目三：先运行 `server_main.cpp` 编译出的服务端（监听 7777 端口），再运行 `client_main.cpp` 编译出的客户端

## 许可证

MIT
