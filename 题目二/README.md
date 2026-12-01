# 题目二：加入快递员任务管理子系统（单机版）

在题目一基础上加入：
- **快递员**角色与登录
- **快递分类**（易碎品 8 元/kg、图书 2 元/本、普通 5 元/kg）— 通过 `Parcel` 基类的虚函数 `getPrice()` 实现多态
- **三态流转**：待揽收 → 待签收 → 已签收
- **管理员分配 + 快递员揽收**：揽收后自动从管理员账户转 50% 给快递员
- 各类**错误处理**（余额不足、非法输入、删除快递员前清空任务等）

## 编译

```bash
g++ -std=c++17 -O2 -o logistics2.exe \
    main.cpp Util.cpp \
    Account.cpp User.cpp Admin.cpp Courier.cpp \
    Parcel.cpp FragileParcel.cpp BookParcel.cpp NormalParcel.cpp \
    DataStore.cpp LogisticsSystem.cpp
```

## 默认管理员

`admin / admin123`
