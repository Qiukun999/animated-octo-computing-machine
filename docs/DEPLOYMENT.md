# 部署文档

## 快速开始指南

本文档提供详细的部署步骤，帮助您在 Windows 和 Linux 环境下快速搭建和运行大学生个人发展规划管理系统。

## 目录
1. [环境准备](#环境准备)
2. [Windows 部署](#windows-部署)
3. [Debian/Ubuntu Linux 部署](#debianubuntu-linux-部署)
4. [运行系统](#运行系统)
5. [生产环境部署](#生产环境部署)
6. [故障排查](#故障排查)

---

## 环境准备

### 最低系统要求
- **CPU**: 双核处理器
- **内存**: 2GB RAM
- **磁盘空间**: 500MB（包括编译工具）
- **操作系统**: Windows 10+, Debian 10+, Ubuntu 18.04+

### 技术栈
- **后端**: C++14, Crow Web Framework v1.2.0
- **数据库**: SQLite3 3.47.2
- **网络库**: ASIO v1.30.2 (standalone)
- **前端**: HTML5, CSS3, JavaScript (Bootstrap 5)

### 依赖说明

**✅ 本项目已包含所有依赖，无需额外安装！**

所有依赖库都以 header-only 或 amalgamation 形式包含在 `include/` 目录中：
- `include/crow_all.h` - Crow 框架 v1.2.0
- `include/sqlite3.h` 和 `include/sqlite3.c` - SQLite3 amalgamation
- `include/asio.hpp` 和 `include/asio/` - ASIO v1.30.2 standalone

---

## Windows 部署

### 方法1：使用 build.bat 一键编译（推荐）

项目已配置好所有依赖，无需额外安装。

#### 前置条件
- Visual Studio 2019 或 2022 Community 版本（包含 C++ 桌面开发工具）

#### 步骤

1. **安装 Visual Studio 2019/2022**

   下载地址：https://visualstudio.microsoft.com/downloads/

   安装时选择：
   - ✅ 使用 C++ 的桌面开发
   - ✅ MSVC v142 - VS 2019 C++ x64/x86 生成工具
   - ✅ Windows 10 SDK

2. **编译项目**

   打开命令提示符（CMD），进入项目目录：
   ```cmd
   cd "C:\Users\Administrator\Desktop\大学生个人发展规划"
   build.bat
   ```

   编译成功后会显示：
   ```
   Compilation successful!
   Run: cd bin && pdp_server.exe
   ```

3. **运行服务器**
   ```cmd
   cd bin
   pdp_server.exe
   ```

4. **访问系统**

   打开浏览器访问：
   - 本地访问：http://localhost:8080
   - 局域网访问：http://你的IP:8080

---

### 方法2：使用 CMake 编译（跨平台统一构建）

如果需要 IDE 集成、增量编译或跨平台统一构建方式，可以使用 CMake。

#### 前置条件
- Visual Studio 2019 或 2022 Community 版本
- CMake 3.10+ （下载：https://cmake.org/download/）

#### 步骤

1. **安装 CMake**
   
   下载并安装 CMake，安装时勾选 "Add CMake to system PATH"

2. **使用命令行编译**

   ```cmd
   cd "C:\Users\Administrator\Desktop\大学生个人发展规划"
   
   # 创建构建目录
   mkdir build
   cd build
   
   # 配置（自动检测 Visual Studio）
   cmake ..
   
   # 编译 Release 版本
   cmake --build . --config Release
   
   # 运行
   cd bin\Release
   pdp_server.exe
   ```

3. **或使用 CMake GUI**

   - 打开 CMake GUI
   - Source: 选择项目根目录
   - Build: 选择 build 目录
   - 点击 Configure → 选择 Visual Studio 版本
   - 点击 Generate
   - 点击 Open Project（在 Visual Studio 中打开）

#### 优势
- ✅ 支持增量编译（只编译修改的文件）
- ✅ 可生成 Visual Studio 项目文件（.sln）
- ✅ 与 Linux 构建方式统一
- ✅ 适合 CI/CD 自动化

---

## Debian/Ubuntu Linux 部署

### 方法1：快速编译（推荐）

项目已包含所有依赖，只需安装编译工具即可。

#### 步骤1: 安装编译工具

```bash
# 更新包列表
sudo apt-get update

# 安装编译工具
sudo apt-get install -y build-essential g++
```

#### 步骤2: 编译项目

创建编译脚本 `build.sh`：

```bash
#!/bin/bash
mkdir -p bin

# 编译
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

# 设置执行权限
chmod +x bin/pdp_server

echo "编译完成！运行: cd bin && ./pdp_server"
```

执行编译：
```bash
chmod +x build.sh
./build.sh
```

#### 步骤3: 运行服务器

```bash
cd bin
./pdp_server
```

---

### 方法2：使用 CMake 编译（跨平台统一构建）

如果需要与 Windows 统一构建方式，或需要增量编译，可以使用 CMake。

#### 步骤1: 安装工具

```bash
# 安装编译工具和 CMake
sudo apt-get update
sudo apt-get install -y build-essential g++ cmake
```

#### 步骤2: 编译

```bash
cd /path/to/大学生个人发展规划

# 创建构建目录
mkdir -p build && cd build

# 配置
cmake .. -DCMAKE_BUILD_TYPE=Release

# 编译（使用多核加速）
make -j$(nproc)

# 运行
cd bin
./pdp_server
```

#### 优势
- ✅ 支持增量编译（只编译修改的文件）
- ✅ 与 Windows 构建方式统一
- ✅ 适合大型项目和 CI/CD

---

## 运行系统

### 启动服务器

**Windows:**
```cmd
cd bin
pdp_server.exe
```

**Linux:**
```bash
cd bin
./pdp_server
```

服务器启动后会显示：
```
数据库初始化成功
(2026-04-23 20:44:00) [INFO ] Crow/1.2.0 server is running at http://0.0.0.0:8080 using 4 threads
```

### 访问系统

- **本地访问**: http://localhost:8080
- **局域网访问**: http://服务器IP:8080
- **前端页面**: http://localhost:8080/index.html

### 测试 API

```bash
# 测试课程 API
curl http://localhost:8080/api/courses

# 测试 GPA 计算
curl http://localhost:8080/api/grades/gpa

# 测试报告生成
curl http://localhost:8080/api/report
```

---

## 生产环境部署

### 使用 systemd 管理服务（Linux）

1. **创建服务文件**

```bash
sudo nano /etc/systemd/system/pdp-server.service
```

内容：
```ini
[Unit]
Description=Personal Development Planning System
After=network.target

[Service]
Type=simple
User=www-data
Group=www-data
WorkingDirectory=/opt/pdp-system/bin
ExecStart=/opt/pdp-system/bin/pdp_server
Restart=always
RestartSec=10

# 安全设置
NoNewPrivileges=true
PrivateTmp=true
ProtectSystem=strict
ProtectHome=true
ReadWritePaths=/opt/pdp-system/bin

[Install]
WantedBy=multi-user.target
```

2. **启动服务**

```bash
# 重载 systemd 配置
sudo systemctl daemon-reload

# 启动服务
sudo systemctl start pdp-server

# 设置开机自启
sudo systemctl enable pdp-server

# 查看状态
sudo systemctl status pdp-server

# 查看日志
sudo journalctl -u pdp-server -f
```

---

### 使用 Nginx 反向代理

1. **安装 Nginx**

```bash
sudo apt-get install nginx
```

2. **配置 Nginx**

创建配置文件：
```bash
sudo nano /etc/nginx/sites-available/pdp-system
```

内容：
```nginx
server {
    listen 80;
    server_name your-domain.com;

    # 访问日志
    access_log /var/log/nginx/pdp-access.log;
    error_log /var/log/nginx/pdp-error.log;

    # 反向代理到后端
    location / {
        proxy_pass http://localhost:8080;
        proxy_http_version 1.1;
        proxy_set_header Upgrade $http_upgrade;
        proxy_set_header Connection 'upgrade';
        proxy_set_header Host $host;
        proxy_set_header X-Real-IP $remote_addr;
        proxy_set_header X-Forwarded-For $proxy_add_x_forwarded_for;
        proxy_set_header X-Forwarded-Proto $scheme;
        proxy_cache_bypass $http_upgrade;
    }

    # 静态文件缓存
    location ~* \.(jpg|jpeg|png|gif|ico|css|js)$ {
        proxy_pass http://localhost:8080;
        expires 1y;
        add_header Cache-Control "public, immutable";
    }
}
```

3. **启用配置**

```bash
# 创建符号链接
sudo ln -s /etc/nginx/sites-available/pdp-system /etc/nginx/sites-enabled/

# 测试配置
sudo nginx -t

# 重启 Nginx
sudo systemctl restart nginx
```

4. **配置 HTTPS（使用 Let's Encrypt）**

```bash
# 安装 Certbot
sudo apt-get install certbot python3-certbot-nginx

# 获取证书
sudo certbot --nginx -d your-domain.com

# 自动续期
sudo certbot renew --dry-run
```

---

### 使用 Docker 部署（可选）

创建 `Dockerfile`：

```dockerfile
FROM debian:bullseye-slim

# 安装依赖
RUN apt-get update && apt-get install -y \
    build-essential \
    g++ \
    cmake \
    libsqlite3-dev \
    wget \
    && rm -rf /var/lib/apt/lists/*

# 设置工作目录
WORKDIR /app

# 复制项目文件
COPY . .

# 下载依赖
RUN cd include && \
    wget https://github.com/CrowCpp/Crow/releases/download/v1.2.0/crow_all.h

# 编译
RUN mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j$(nproc)

# 准备运行环境
RUN mkdir -p /app/runtime && \
    cp build/bin/pdp_server /app/runtime/ && \
    cp -r src/frontend /app/runtime/ && \
    mkdir -p /app/runtime/src/database && \
    cp src/database/init_db.sql /app/runtime/src/database/

WORKDIR /app/runtime

EXPOSE 8080

CMD ["./pdp_server"]
```

构建和运行：
```bash
# 构建镜像
docker build -t pdp-system .

# 运行容器
docker run -d -p 8080:8080 --name pdp-server pdp-system

# 查看日志
docker logs -f pdp-server
```

---

## 故障排查

### Windows 常见问题

#### 问题1: 找不到 Visual Studio

**错误信息**:
```
错误: 未找到 Visual Studio 2019 或 2022
```

**解决方案**:
1. 确认已安装 Visual Studio 2019/2022 Community
2. 检查安装路径是否为默认路径
3. 手动修改 `build.bat` 中的 VS 路径

#### 问题2: 编译错误 - 找不到 crow_all.h

**解决方案**:
确保项目 `include/` 目录包含所有依赖文件。如果文件缺失，请从完整的项目源码中获取。

#### 问题3: 局域网访问数据加载失败

**原因**: 旧版本 API URL 硬编码为 localhost

**解决方案**: 已在最新版本修复，重新编译即可。

---

### Linux 常见问题

#### 问题1: 编译错误 - 找不到头文件

**解决方案**:
确保 `include/` 目录包含所有依赖文件：
- crow_all.h
- sqlite3.h 和 sqlite3.c
- asio.hpp 和 asio/ 目录

#### 问题2: 运行时错误 - Permission denied

**解决方案**:
```bash
chmod +x bin/pdp_server
```

#### 问题3: 端口被占用

**错误信息**:
```
Address already in use
```

**解决方案**:
```bash
# 查找占用 8080 端口的进程
sudo lsof -i :8080

# 杀死进程
sudo kill -9 <PID>

# 或者修改代码使用其他端口
```

#### 问题4: 数据库初始化失败

**错误信息**:
```
无法打开初始化脚本: src/database/init_db.sql
```

**解决方案**:
```bash
# 确保目录结构正确
mkdir -p bin/src/database
cp src/database/init_db.sql bin/src/database/

# 确保在 bin 目录下运行
cd bin
./pdp_server
```

---

## 性能优化

### 编译优化

**Windows:**
```cmd
REM build.bat 已包含 /O2 优化
```

**Linux:**
```bash
# 使用 -O3 优化
g++ -std=c++14 -O3 -march=native ...

# 或使用 CMake Release 模式
cmake .. -DCMAKE_BUILD_TYPE=Release
```

### 运行时优化

1. **启用多线程**（Crow 默认已启用）

2. **数据库优化**
```sql
-- 为常用查询添加索引
CREATE INDEX idx_courses_user ON courses(user_id);
CREATE INDEX idx_grades_user ON grades(user_id);
CREATE INDEX idx_experiences_user ON experiences(user_id);
```

3. **Nginx 缓存配置**
```nginx
# 启用 gzip 压缩
gzip on;
gzip_types text/plain text/css application/json application/javascript;

# 静态文件缓存
location ~* \.(jpg|jpeg|png|gif|ico|css|js)$ {
    expires 1y;
    add_header Cache-Control "public, immutable";
}
```

---

## 备份与恢复

### 备份数据库

```bash
# 简单备份
cp bin/pdp_system.db bin/pdp_system_backup_$(date +%Y%m%d).db

# 使用 SQLite 备份命令
sqlite3 bin/pdp_system.db ".backup bin/pdp_system_backup.db"

# 导出为 SQL
sqlite3 bin/pdp_system.db .dump > pdp_system_backup.sql
```

### 恢复数据库

```bash
# 从备份恢复
cp bin/pdp_system_backup.db bin/pdp_system.db

# 从 SQL 文件恢复
sqlite3 bin/pdp_system.db < pdp_system_backup.sql
```

### 自动备份脚本（Linux）

```bash
#!/bin/bash
# backup.sh

BACKUP_DIR="/opt/pdp-backups"
DB_FILE="/opt/pdp-system/bin/pdp_system.db"
DATE=$(date +%Y%m%d_%H%M%S)

mkdir -p $BACKUP_DIR
sqlite3 $DB_FILE ".backup $BACKUP_DIR/pdp_system_$DATE.db"

# 保留最近 30 天的备份
find $BACKUP_DIR -name "pdp_system_*.db" -mtime +30 -delete

echo "Backup completed: $BACKUP_DIR/pdp_system_$DATE.db"
```

添加到 crontab：
```bash
# 每天凌晨 2 点备份
0 2 * * * /opt/pdp-system/backup.sh
```

---

## 安全建议

1. **不要在生产环境使用默认配置**
   - 修改默认端口
   - 添加身份验证
   - 限制 CORS 来源

2. **启用 HTTPS**
   - 使用 Let's Encrypt 免费证书
   - 配置 Nginx SSL

3. **定期备份数据库**
   - 设置自动备份脚本
   - 异地备份

4. **限制数据库文件权限**
```bash
chmod 600 bin/pdp_system.db
chown www-data:www-data bin/pdp_system.db
```

5. **使用防火墙**
```bash
# 只允许特定 IP 访问
sudo ufw allow from 192.168.1.0/24 to any port 8080

# 或者只允许通过 Nginx 访问
sudo ufw deny 8080
sudo ufw allow 80
sudo ufw allow 443
```

---

## 监控与日志

### 查看日志

**systemd 服务日志:**
```bash
sudo journalctl -u pdp-server -f
```

**Nginx 日志:**
```bash
tail -f /var/log/nginx/pdp-access.log
tail -f /var/log/nginx/pdp-error.log
```

### 监控脚本

```bash
#!/bin/bash
# monitor.sh

while true; do
    if ! curl -s http://localhost:8080/api/courses > /dev/null; then
        echo "$(date): Service is down, restarting..."
        sudo systemctl restart pdp-server
    fi
    sleep 60
done
```

---

## 版本信息

- **文档版本**: 2.0
- **最后更新**: 2026年4月
- **适用系统版本**: v1.0.0

---

## 联系支持

如遇到部署问题，请：
1. 查看本文档的故障排查部分
2. 检查 GitHub Issues
3. 提供详细的错误信息和系统环境

---

## 附录

### 完整的目录结构

```
大学生个人发展规划/
├── bin/                          # 编译输出目录
│   ├── pdp_server.exe           # 可执行文件
│   ├── pdp_system.db            # 数据库文件（运行时生成）
│   ├── frontend/                # 前端文件
│   │   ├── index.html
│   │   ├── css/
│   │   └── js/
│   └── src/database/            # 数据库脚本
│       └── init_db.sql
├── src/
│   ├── backend/                 # 后端源代码
│   │   ├── main.cpp
│   │   └── database.cpp
│   ├── frontend/                # 前端源代码
│   └── database/                # 数据库脚本
│       └── init_db.sql
├── include/                     # 头文件和依赖
│   ├── crow_all.h              # Crow 框架
│   ├── database.h              # 数据库接口
│   ├── sqlite3.h               # SQLite3 头文件
│   ├── sqlite3.c               # SQLite3 源文件
│   ├── asio.hpp                # ASIO 头文件
│   └── asio/                   # ASIO 库
├── docs/                        # 文档
│   └── DEPLOYMENT.md           # 本文档
├── build.bat                    # Windows 编译脚本
├── BUILD_GUIDE_WINDOWS.md      # Windows 编译指南
├── CMakeLists.txt              # CMake 配置
└── README.md                    # 项目说明
```

### 依赖版本列表

| 组件 | 版本 | 说明 |
|------|------|------|
| Crow | v1.2.0 | Web 框架 |
| SQLite3 | 3.47.2 | 数据库 |
| ASIO | v1.30.2 | 网络库 |
| C++ 标准 | C++14 | 编译标准 |
| Visual Studio | 2019/2022 | Windows 编译器 |
| GCC | 7.0+ | Linux 编译器 |
| CMake | 3.10+ | 构建工具（可选）|

---

**祝您部署顺利！**
