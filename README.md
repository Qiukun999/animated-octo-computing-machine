# 大学生个人发展规划管理系统

基于 Web 的大学生个人发展规划管理系统，帮助大学生记录和管理课程、成绩、项目经历、竞赛经历、荣誉奖项等信息，并生成个人成长报告。

## 项目简介

本系统旨在为大学生提供一个统一的平台，用于：
- 记录大学四年的成长轨迹
- 管理课程信息和成绩
- 自动计算GPA和学分统计
- 记录项目、竞赛、实习等经历
- 管理荣誉奖项
- 生成个人成长报告和简历

## 技术栈

### 后端
- **语言**: C++14
- **Web框架**: Crow (轻量级C++ Web框架)
- **数据库**: SQLite3

### 前端
- **HTML5 + CSS3 + JavaScript**
- **Bootstrap 5.1.3** (UI框架)
- **原生JavaScript** (无需额外框架)

## 功能模块

### 1. 课程管理
- 添加、修改、删除课程信息
- 记录课程名称、学期、学分、课程类型、任课教师等
- 按学期筛选课程

### 2. 成绩管理
- 录入和管理成绩
- 自动计算绩点（基于标准绩点规则）
- 自动计算GPA和平均分
- 统计总学分

### 3. 经历管理
- 记录项目经历、竞赛经历、实习经历、社会实践
- 记录角色、时间、内容描述、收获技能等
- 分类展示

### 4. 奖项管理
- 记录奖学金、荣誉称号、竞赛奖项、资格证书
- 按类别和级别分类
- 时间排序展示

### 5. 个人成长报告
- 汇总展示所有信息
- 生成简历式页面
- 支持打印和导出PDF

## 系统架构

```
项目根目录/
├── CMakeLists.txt          # CMake构建配置
├── README.md               # 项目说明文档
├── include/                # 头文件目录
│   └── database.h          # 数据库操作类
├── src/
│   ├── backend/            # 后端源码
│   │   ├── main.cpp        # 主程序入口
│   │   └── database.cpp    # 数据库实现
│   ├── database/           # 数据库脚本
│   │   └── init_db.sql     # 数据库初始化脚本
│   └── frontend/           # 前端文件
│       ├── index.html      # 首页
│       ├── css/
│       │   └── style.css   # 样式文件
│       ├── js/
│       │   ├── api.js      # API封装
│       │   ├── index.js    # 首页逻辑
│       │   ├── courses.js  # 课程管理
│       │   ├── grades.js   # 成绩管理
│       │   ├── experiences.js  # 经历管理
│       │   ├── achievements.js # 奖项管理
│       │   └── report.js   # 报告生成
│       └── pages/          # 功能页面
│           ├── courses.html
│           ├── grades.html
│           ├── experiences.html
│           ├── achievements.html
│           └── report.html
└── docs/                   # 文档目录
```

## 环境要求

### 编译环境
- **操作系统**: Windows / Linux / macOS
- **编译器**: 
  - Windows: Visual Studio 2019/2022 (MSVC)
  - Linux: GCC 5+ 或 Clang 3.4+
  - macOS: Clang (Xcode Command Line Tools)
- **C++ 标准**: C++14

### 依赖库（已包含）
本项目所有依赖已包含在 `include/` 目录中，无需额外安装：
- **Crow v1.2.0** - Web 框架（header-only）
- **SQLite3 3.47.2** - 数据库（amalgamation 单文件源码）
- **ASIO v1.30.2** - 网络库（standalone header-only）

📖 详细说明请参考：[docs/DEPENDENCIES.md](docs/DEPENDENCIES.md)

## 安装与部署

### 1. 依赖说明

**本项目已包含所有依赖，无需额外安装！**

所有依赖库都以 header-only 或 amalgamation 形式包含在 `include/` 目录中：
- ✅ **Crow v1.2.0** - Web 框架（header-only）
- ✅ **SQLite3 3.47.2** - 数据库（amalgamation 单文件源码）
- ✅ **ASIO v1.30.2** - 网络库（standalone header-only）

### 2. 编译项目

#### Windows

使用提供的编译脚本（推荐）：
```bash
build.bat
```

或手动编译：
```bash
# 设置 Visual Studio 环境
call "C:\Program Files (x86)\Microsoft Visual Studio\2019\Community\VC\Auxiliary\Build\vcvars64.bat"

# 编译
cl /EHsc /std:c++14 /O2 /utf-8 /I"include" ^
   /D_WIN32_WINNT=0x0601 /DASIO_STANDALONE /DASIO_DISABLE_SSL ^
   src\backend\main.cpp src\backend\database.cpp include\sqlite3.c ^
   /Fe:bin\pdp_server.exe /link ws2_32.lib
```

#### Linux

创建编译脚本：
```bash
#!/bin/bash
mkdir -p bin
g++ -std=c++14 -O2 -pthread \
    -I./include \
    -DASIO_STANDALONE \
    -DASIO_DISABLE_SSL \
    src/backend/main.cpp \
    src/backend/database.cpp \
    include/sqlite3.c \
    -o bin/pdp_server \
    -lpthread -ldl

# 复制前端文件
cp -r src/frontend bin/
cp -r src/database bin/src/

echo "编译完成！"
```

#### macOS

与 Linux 相同，使用 g++ 或 clang++：
```bash
clang++ -std=c++14 -O2 -pthread \
    -I./include \
    -DASIO_STANDALONE \
    -DASIO_DISABLE_SSL \
    src/backend/main.cpp \
    src/backend/database.cpp \
    include/sqlite3.c \
    -o bin/pdp_server \
    -lpthread
```

#### 使用 CMake（可选）

如果喜欢使用 CMake：
```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### 3. 运行系统

```bash
cd bin
./pdp_server      # Linux/macOS
pdp_server.exe    # Windows
```

服务器将在 `http://localhost:8080` 启动。

### 4. 访问系统

打开浏览器访问：
```
http://localhost:8080
```

## GPA计算规则

系统采用标准的分数-绩点转换规则：

| 分数区间 | 绩点 |
|---------|------|
| 90-100  | 4.0  |
| 85-89   | 3.7  |
| 82-84   | 3.3  |
| 78-81   | 3.0  |
| 75-77   | 2.7  |
| 72-74   | 2.3  |
| 68-71   | 2.0  |
| 64-67   | 1.5  |
| 60-63   | 1.0  |
| <60     | 0.0  |

**GPA计算公式**：
```
GPA = Σ(课程绩点 × 学分) / Σ学分
```

## API接口文档

### 课程管理
- `GET /api/courses` - 获取所有课程
- `GET /api/courses/{id}` - 获取单个课程
- `POST /api/courses` - 新增课程
- `PUT /api/courses/{id}` - 更新课程
- `DELETE /api/courses/{id}` - 删除课程

### 成绩管理
- `GET /api/grades` - 获取所有成绩
- `POST /api/grades` - 新增成绩
- `PUT /api/grades/{id}` - 更新成绩
- `DELETE /api/grades/{id}` - 删除成绩
- `GET /api/grades/gpa` - 获取GPA统计

### 经历管理
- `GET /api/experiences` - 获取所有经历
- `POST /api/experiences` - 新增经历
- `PUT /api/experiences/{id}` - 更新经历
- `DELETE /api/experiences/{id}` - 删除经历

### 奖项管理
- `GET /api/achievements` - 获取所有奖项
- `POST /api/achievements` - 新增奖项
- `PUT /api/achievements/{id}` - 更新奖项
- `DELETE /api/achievements/{id}` - 删除奖项

### 报告
- `GET /api/report` - 获取个人成长报告

## 数据库设计

系统使用SQLite3数据库，包含以下数据表：

1. **user** - 用户表
2. **course** - 课程表
3. **grade** - 成绩表
4. **experience** - 经历表
5. **achievement** - 奖项表

详细的数据库结构请参考 `src/database/init_db.sql`。

## 默认账户

系统预置了一个演示账户：
- **用户名**: demo
- **密码**: demo123
- **姓名**: 李同学
- **专业**: 数据科学与大数据技术
- **年级**: 2025级
- （我把它改了，改成了我自己的）

## 开发团队

- **组长**: 李超群 - 总体架构、项目管理
- **组员**: 王语上 - 前端页面开发
- **组员**: 罗嘉成 - 数据库设计
- **组员**: 徐梓豪 - 后端实现
- **组员**: 徐睿轩 - 测试与文档

## 常见问题

### 1. 编译错误：找不到 Visual Studio (Windows)
确保已安装 Visual Studio 2019 或 2022 Community 版本，build.bat 会自动检测。

### 2. 编译错误：找不到头文件
确保 `include/` 目录包含以下文件：
- crow_all.h
- sqlite3.h 和 sqlite3.c
- asio.hpp 和 asio/ 目录
- database.h

### 3. 运行时错误：无法打开数据库
确保程序有权限在当前目录创建数据库文件，或检查 `src/database/init_db.sql` 路径是否正确。

### 4. 前端无法连接后端
检查后端服务是否正常运行在 8080 端口，并确保没有防火墙阻止。

### 5. CORS 跨域问题
系统已内置 CORS 支持，支持从任何域名访问 API。如需限制访问来源，可修改 main.cpp 中的 CORS 配置。

## 后续扩展

系统可以继续扩展以下功能：
- 数据可视化（图表展示GPA趋势、学分分布等）
- 智能简历生成（根据模板自动生成简历）
- 多用户支持（用户注册、登录、权限管理）
- 云端存储（支持数据备份和同步）
- 职业规划建议（基于成绩和经历的智能推荐）
- 移动端适配（响应式设计优化）

## 许可证

本项目仅用于课程设计和学习目的。

## 联系方式

如有问题或建议，请联系项目组成员。

---

**项目完成时间**: 2026年6月

**课程**: 软件工程课程设计
## 团队分工

| 成员 | 分工模块 | 负责文件 | 主要工作 |
|---|---|---|---|
| 李超群（组长） | 后端框架、数据库与接口总控 | `src/backend/main.cpp`、`src/backend/database.cpp`、`include/database.h`、`src/database/init_db.sql`、`CMakeLists.txt`、`build.bat` | 负责系统总体架构协调、后端服务搭建、接口路由设计、数据库连接、数据库初始化脚本和项目构建配置。 |
| 王语上 | 课程管理模块 | `src/frontend/pages/courses.html`、`src/frontend/js/courses.js` | 负责课程管理页面开发，实现课程信息的新增、查询、修改、删除，以及课程列表展示和前后端数据交互。 |
| 罗嘉成 | 成绩管理与 GPA 模块 | `src/frontend/pages/grades.html`、`src/frontend/js/grades.js` | 负责成绩管理页面开发，实现成绩录入、成绩修改删除、成绩列表展示、平均分统计和 GPA 统计展示。 |
| 徐睿轩 | 经历管理与奖项管理模块 | `src/frontend/pages/experiences.html`、`src/frontend/js/experiences.js`、`src/frontend/pages/achievements.html`、`src/frontend/js/achievements.js` | 负责经历管理和奖项管理页面开发，实现项目经历、竞赛经历、实习经历、社会实践、奖学金、荣誉、证书等信息的增删改查。 |
| 徐梓豪 | 首页、报告、统一样式、文档与测试 | `src/frontend/index.html`、`src/frontend/js/index.js`、`src/frontend/pages/report.html`、`src/frontend/js/report.js`、`src/frontend/js/api.js`、`src/frontend/css/style.css`、`README.md`、`docs/`、`基于Web的大学生个人发展规划管理系统设计报告.md` | 负责系统首页、个人成长报告页面、前端公共 API 封装、统一样式设计、项目说明文档、部署说明文档和最终功能测试。 |
| 成员 | 分工模块 | 负责文件 | 主要工作 |
|---|---|---|---|
| 李超群（组长） | 后端框架、数据库与接口总控 | `src/backend/main.cpp`、`src/backend/database.cpp`、`include/database.h`、`src/database/init_db.sql`、`CMakeLists.txt`、`build.bat` | 负责系统总体架构协调、后端服务搭建、接口路由设计、数据库连接、数据库初始化脚本和项目构建配置。 |
| 王语上 | 课程管理模块 | `src/frontend/pages/courses.html`、`src/frontend/js/courses.js` | 负责课程管理页面开发，实现课程信息的新增、查询、修改、删除，以及课程列表展示和前后端数据交互。 |
| 罗嘉成 | 成绩管理与 GPA 模块 | `src/frontend/pages/grades.html`、`src/frontend/js/grades.js` | 负责成绩管理页面开发，实现成绩录入、成绩修改删除、成绩列表展示、平均分统计和 GPA 统计展示。 |
| 徐睿轩 | 经历管理与奖项管理模块 | `src/frontend/pages/experiences.html`、`src/frontend/js/experiences.js`、`src/frontend/pages/achievements.html`、`src/frontend/js/achievements.js` | 负责经历管理和奖项管理页面开发，实现项目经历、竞赛经历、实习经历、社会实践、奖学金、荣誉、证书等信息的增删改查。 |
| 徐梓豪 | 首页、报告、统一样式、文档与测试 | `src/frontend/index.html`、`src/frontend/js/index.js`、`src/frontend/pages/report.html`、`src/frontend/js/report.js`、`src/frontend/js/api.js`、`src/frontend/css/style.css`、`README.md`、`docs/`、`基于Web的大学生个人发展规划管理系统设计报告.md` | 负责系统首页、个人成长报告页面、前端公共 API 封装、统一样式设计、项目说明文档、部署说明文档和最终功能测试。 |
