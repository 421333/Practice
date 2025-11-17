cmake_minimum_required(VERSION 3.10)
project(ConnectionPool)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找MySQL客户端库
find_package(PkgConfig REQUIRED)
pkg_check_modules(MYSQL REQUIRED mysqlclient)

# 添加头文件路径
include_directories(${MYSQL_INCLUDE_DIRS})

# 添加可执行文件
add_executable(connection_pool main.cpp connection_pool.cpp)

# 链接MySQL库
target_link_libraries(connection_pool ${MYSQL_LIBRARIES} pthread)

# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

