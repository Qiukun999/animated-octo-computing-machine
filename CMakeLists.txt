cmake_minimum_required(VERSION 3.10)
project(PersonalDevelopmentPlanningSystem)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 包含目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 查找SQLite3
find_package(SQLite3 REQUIRED)
include_directories(${SQLite3_INCLUDE_DIRS})

# 查找Threads库（Crow需要）
find_package(Threads REQUIRED)

# Crow框架（header-only）
# 假设Crow已经安装或者在include目录中
# 如果使用vcpkg: vcpkg install crow
# 如果手动安装，确保crow_all.h在include路径中

# 源文件
set(SOURCES
    src/backend/main.cpp
    src/backend/database.cpp
)

# 创建可执行文件
add_executable(pdp_server ${SOURCES})

# 链接库
target_link_libraries(pdp_server
    ${SQLite3_LIBRARIES}
    Threads::Threads
)

# Windows特定设置
if(WIN32)
    target_link_libraries(pdp_server ws2_32)
endif()

# 复制前端文件到构建目录
file(COPY ${CMAKE_SOURCE_DIR}/src/frontend/ DESTINATION ${CMAKE_BINARY_DIR}/bin/frontend)
file(COPY ${CMAKE_SOURCE_DIR}/src/database/ DESTINATION ${CMAKE_BINARY_DIR}/bin/src/database)

# 安装规则
install(TARGETS pdp_server DESTINATION bin)
install(DIRECTORY src/frontend/ DESTINATION bin/frontend)
install(DIRECTORY src/database/ DESTINATION bin/src/database)

# 打印配置信息
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ Standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "SQLite3 found: ${SQLite3_FOUND}")
