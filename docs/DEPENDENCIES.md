# 依赖说明文档

## 概述

本项目所有依赖都以 **header-only** 或 **amalgamation** 形式包含在 `include/` 目录中，**无需额外安装**。

本文档说明这些依赖的来源和版本信息，供需要更新依赖或了解项目构建历史的开发者参考。

---

## 版本说明

本项目使用的依赖版本并非最新版本，这是出于以下考虑：

| 依赖 | 当前版本 | 最新版本（2026年4月） | 说明 |
|-----|---------|---------------------|------|
| **Crow** | v1.2.0 | v1.3.2 | 稳定版本，已充分测试 |
| **ASIO** | v1.30.2 | v1.38.0 | 与 Crow v1.2.0 兼容 |
| **SQLite3** | 3.47.2 | 3.53.0 | 功能完整，性能稳定 |

### 为什么不使用最新版本？

1. **稳定性优先** - 旧版本经过长时间验证，bug 更少
2. **兼容性保证** - 避免新版本 API 变化导致的兼容性问题
3. **依赖关系** - Crow 可能依赖特定版本的 ASIO
4. **测试成本** - 升级需要重新测试所有功能
5. **"能跑就别动"** - 当前版本已满足项目需求

### 是否需要升级？

**不需要**，除非：
- 遇到已知 bug，新版本修复了
- 需要新版本的特定功能
- 安全漏洞需要修复

如果项目运行正常，**建议保持当前版本**。

---

## 依赖列表

### 1. Crow Web Framework

- **版本**: v1.2.0
- **类型**: Header-only（单头文件）
- **文件**: `include/crow_all.h`
- **官方仓库**: https://github.com/CrowCpp/Crow
- **下载地址**: https://github.com/CrowCpp/Crow/releases/download/v1.2.0/crow_all.h

**获取方式**：
```bash
curl -L -o include/crow_all.h \
  https://github.com/CrowCpp/Crow/releases/download/v1.2.0/crow_all.h
```

**说明**：
- Crow 是一个轻量级的 C++ Web 框架，类似于 Python 的 Flask
- 完全 header-only，无需编译和链接
- 内置路由、JSON 支持、中间件等功能

---

### 2. SQLite3

- **版本**: 3.47.2 (amalgamation)
- **类型**: Amalgamation（单文件源码）
- **文件**: 
  - `include/sqlite3.h` - 头文件
  - `include/sqlite3.c` - 实现源码
  - `include/sqlite3ext.h` - 扩展接口
- **官方网站**: https://www.sqlite.org/
- **下载地址**: https://www.sqlite.org/2024/sqlite-amalgamation-3470200.zip

**获取方式**：
```bash
# 下载
curl -L "https://www.sqlite.org/2024/sqlite-amalgamation-3470200.zip" \
  -o sqlite-amalgamation.zip

# 解压
unzip sqlite-amalgamation.zip

# 复制文件
cp sqlite-amalgamation-3470200/sqlite3.h include/
cp sqlite-amalgamation-3470200/sqlite3.c include/
cp sqlite-amalgamation-3470200/sqlite3ext.h include/

# 清理
rm -rf sqlite-amalgamation-3470200 sqlite-amalgamation.zip
```

**说明**：
- SQLite amalgamation 是官方提供的单文件版本
- 包含完整的 SQLite 实现（约 9MB 源码）
- 直接编译到项目中，无需外部库文件

---

### 3. ASIO (Standalone)

- **版本**: v1.30.2
- **类型**: Header-only（独立版本）
- **文件**: 
  - `include/asio.hpp` - 主头文件
  - `include/asio/` - 实现头文件目录
- **官方仓库**: https://github.com/chriskohlhoff/asio
- **下载地址**: https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.tar.gz

**获取方式**：
```bash
# 下载
curl -L "https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.tar.gz" \
  -o asio.tar.gz

# 解压
tar -xzf asio.tar.gz

# 复制头文件
cp -r asio-asio-1-30-2/asio/include/asio.hpp include/
cp -r asio-asio-1-30-2/asio/include/asio include/

# 清理
rm -rf asio-asio-1-30-2 asio.tar.gz
```

**说明**：
- ASIO 是跨平台的异步 I/O 库
- Standalone 版本不依赖 Boost
- Crow 框架内部使用 ASIO 处理网络通信
- 完全 header-only，无需编译

---

## 为什么使用 Header-only/Amalgamation？

### 优点

1. **零依赖安装**
   - 不需要 vcpkg、apt-get、brew 等包管理器
   - 不需要预编译库文件（.lib/.a/.so）
   - 克隆项目即可编译

2. **跨平台兼容**
   - Windows、Linux、macOS 使用相同的源码
   - 不受系统库版本差异影响
   - 编译器直接优化整个代码

3. **部署简单**
   - 只需一个可执行文件
   - 无需安装运行时库
   - 适合嵌入式和独立部署

4. **版本锁定**
   - 依赖版本固定，不会因系统更新而变化
   - 避免"在我机器上能跑"的问题
   - 便于复现和调试

### 缺点

1. **编译时间较长**
   - 首次编译需要编译所有依赖源码
   - SQLite3 的 9MB 源码需要几秒钟
   - 解决方案：使用 CMake 增量编译

2. **可执行文件较大**
   - 所有代码都编译进可执行文件
   - 本项目约 2-3MB（已优化）
   - 对于 Web 应用来说可以接受

---

## 更新依赖

如果需要更新依赖到新版本：

### 更新 Crow

```bash
# 检查最新版本
# https://github.com/CrowCpp/Crow/releases

# 下载指定版本（推荐使用 release 版本）
curl -L -o include/crow_all.h \
  https://github.com/CrowCpp/Crow/releases/download/v1.2.0/crow_all.h

# 或下载最新开发版（不推荐）
curl -L -o include/crow_all.h \
  https://raw.githubusercontent.com/CrowCpp/Crow/master/include/crow_all.h
```

### 更新 SQLite3

```bash
# 检查最新版本
# https://www.sqlite.org/download.html

# 下载新版本（替换版本号）
curl -L "https://www.sqlite.org/2024/sqlite-amalgamation-XXXXXXX.zip" \
  -o sqlite-amalgamation.zip

# 解压并替换
unzip sqlite-amalgamation.zip
cp sqlite-amalgamation-*/sqlite3.* include/
rm -rf sqlite-amalgamation-*
```

### 更新 ASIO

```bash
# 检查最新版本
# https://github.com/chriskohlhoff/asio/releases

# 下载新版本（替换版本号）
curl -L "https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-X-XX-X.tar.gz" \
  -o asio.tar.gz

# 解压并替换
tar -xzf asio.tar.gz
cp -r asio-asio-*/asio/include/asio* include/
rm -rf asio-asio-* asio.tar.gz
```

---

## 系统库依赖

除了上述第三方库，项目还需要系统提供的库：

### Windows
- **ws2_32.lib** - Windows Socket 2 库（网络通信）
- 由 Windows SDK 提供，Visual Studio 自动链接

### Linux
- **pthread** - POSIX 线程库
- **dl** - 动态链接库
- 由系统提供：`-lpthread -ldl`

---

## 许可证

- **Crow**: BSD 3-Clause License
- **SQLite3**: Public Domain（公有领域）
- **ASIO**: Boost Software License 1.0

所有依赖都是开源且允许商业使用的。

---

## 参考资料

- Crow 文档: https://crowcpp.org/
- SQLite 文档: https://www.sqlite.org/docs.html
- ASIO 文档: https://think-async.com/Asio/

---

**文档版本**: 1.0  
**最后更新**: 2026年4月24日  
**适用项目版本**: v1.0.0
