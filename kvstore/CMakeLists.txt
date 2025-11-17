# 1. CMake 最低版本要求
cmake_minimum_required(VERSION 3.12)

# 2. 项目名称和语言
project(KeyValueStoreProject CXX)

# 3. 设置 C++ 标准为 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 生成 compile_commands.json 用于语言服务器
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ----------------------------------------------------
# --- 新增行：设置全局 C++ 编译标志 ---
# ${CMAKE_CXX_FLAGS} 保留了 CMake 默认的标志 (比如 -O2 -DNDEBUG 等)
# 我们在后面追加 -g 和 -Wall
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall")
# ----------------------------------------------------

set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 4. 添加可执行文件及其源文件
add_executable(kv_store KvStore.cpp main.cpp)