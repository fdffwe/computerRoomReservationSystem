# 机房预约系统

## 项目简介

本项目是一个基于 Qt5 和 MySQL 的机房预约管理系统，支持多角色（学生、老师、管理员）登录，提供机房预约、审核、用户与房间管理等功能。系统采用 C++ 编写，界面美观，功能完善，适合高校机房预约场景。

## 主要功能

- **多角色登录**：支持学生、老师、管理员三种身份登录。
- **学生功能**：
  - 预约机房（选择日期、时间段、房间，自动校验剩余座位）
  - 查看个人预约、所有预约
  - 注销登录
- **老师功能**：
  - 审核学生预约（通过/拒绝，自动校验剩余座位）
  - 查看所有预约
  - 注销登录
- **管理员功能**：
  - 用户管理（添加/删除用户，查看所有账号信息）
  - 房间管理（添加/删除房间，查看所有机房信息）
  - 预约管理（查看/清空所有预约）
  - 查看个人信息
  - 注销登录

## 代码结构

```
├── CMakeLists.txt           # 顶层 CMake 配置
├── include/                 # 头文件目录
│   ├── iDatabase.h          # 数据库操作接口
│   ├── myDatabase.h         # MySQL 数据库实现
│   ├── login.h              # 登录窗口类
│   ├── manager.h            # 管理员窗口类
│   ├── student.h            # 学生窗口类
│   └── teacher.h            # 老师窗口类
├── resource/
│   ├── database/init.sql    # 数据库初始化 SQL 脚本
│   └── ui/                  # Qt Designer 生成的 UI 文件
├── src/                     # 源码目录
│   ├── main.cpp             # 程序入口
│   ├── login.cpp            # 登录窗口实现
│   ├── manager.cpp          # 管理员窗口实现
│   ├── myDatabase.cpp       # 数据库实现
│   ├── student.cpp          # 学生窗口实现
│   └── teacher.cpp          # 老师窗口实现
├── tests/                   # 单元测试
│   ├── CMakeLists.txt       # 测试 CMake 配置
│   └── test_login.cpp       # 登录模块测试
```

## 依赖环境

- Qt5 (Core, Gui, Sql, Widgets, Test)
- MySQL 数据库
- CMake >= 3.10
- C++11 及以上

## 数据库初始化

1. 启动 MySQL 服务。
2. 使用 `resource/database/init.sql` 初始化数据库：

```bash
mysql -u root -p < resource/database/init.sql
```

- 默认创建数据库 `test`，包含三张表：`user_info`（用户）、`room_info`（机房）、`order_info`（预约）。
- 初始管理员账号：账号 `admin`，密码 `123`，角色为管理员。

## 构建与运行

1. 安装 Qt5 与 MySQL 开发库。
2. 配置并编译：

```bash
mkdir build && cd build
cmake ..
make -j
```

3. 运行主程序：

```bash
./bin/executable
```

## 主要类与文件说明

- `iDatabase.h`：数据库操作抽象接口，定义了连接、查询、执行、用户校验等方法。
- `myDatabase.h/cpp`：数据库接口的 MySQL 实现，负责与底层数据库交互。
- `login.h/cpp`：登录窗口，负责身份校验与登录流程。
- `manager.h/cpp`：管理员主界面，包含用户、房间、预约管理等功能。
- `student.h/cpp`：学生主界面，支持预约、查询等。
- `teacher.h/cpp`：老师主界面，支持预约审核。
- `main.cpp`：程序入口，负责应用初始化与主流程。
- `resource/ui/*.ui`：Qt Designer 设计的界面文件。
- `resource/database/init.sql`：数据库结构及初始数据脚本。

## 测试

- 测试代码位于 `tests/` 目录，使用 Qt Test 框架。
- 编译后可运行测试：

```bash
cd build
ctest
```

或直接运行测试可执行文件：

```bash
./test_e
```

## 常见问题

- **数据库连接失败**：请检查 `main.cpp` 中数据库连接参数（主机、用户名、密码、端口等）与实际环境一致。
- **UI 显示异常**：请确保 Qt5 安装完整，且 UI 文件未被修改或丢失。
- **权限问题**：请确保数据库用户有足够权限操作 test 数据库。

## 贡献与许可

本项目仅供学习交流，欢迎提出建议和改进。

---

如需详细开发文档或有其他问题，请联系作者。
