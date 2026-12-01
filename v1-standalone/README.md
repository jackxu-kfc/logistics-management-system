# 题目一：物流业务管理 + 用户管理子系统（单机版）

## 编译

需要 C++17 编译器。

```bash
# 使用 g++（MinGW / WSL）
g++ -std=c++17 -O2 -o logistics1.exe main.cpp Util.cpp Account.cpp User.cpp Admin.cpp Parcel.cpp DataStore.cpp LogisticsSystem.cpp

# 或 MSVC
cl /std:c++17 /EHsc main.cpp Util.cpp Account.cpp User.cpp Admin.cpp Parcel.cpp DataStore.cpp LogisticsSystem.cpp /Fe:logistics1.exe
```

## 运行

```
./logistics1.exe
```

首次运行会自动生成默认管理员账户：
- 账号：`admin`
- 密码：`admin123`

数据持久化文件：
- `accounts.txt`：所有账户（管理员 + 用户）
- `parcels.txt`：所有快递记录
- `counter.txt`：单号计数器
