cmake_minimum_required(VERSION 3.16)

project(sylar)

# 生成 compile_commands.json 用于语言服务器
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 使用 FetchContent 管理第三方依赖
include(FetchContent)

# 下载并配置 yaml-cpp
FetchContent_Declare(
  yaml-cpp
  GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
  GIT_TAG 0.8.0  # 使用稳定版本
  GIT_SHALLOW TRUE  # 只下载最新提交，加快速度
)

# 禁用 yaml-cpp 的测试和工具，只编译库
set(YAML_CPP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(YAML_CPP_BUILD_CONTRIB OFF CACHE BOOL "" FORCE)
set(YAML_BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(yaml-cpp)

# CMAKE_VERBOSE_MAKEFILE的作用是让make在执行时显示详细信息
# 这样可以帮助我们调试CMake文件，了解编译和链接的具体
set(CMAKE_VERBOSE_MAKEFILE ON)

# 设置C++编译选项
# $ENV{CXXFLAGS}: 这个变量允许我们从环境变量中继承编译选项
# -rdynamic: 这个选项告诉链接器将所有符号添加到动态符号表中
# -std=c++11: 使用C++11标准进行编译
# -Wall: 启用所有警告信息
# -Wextra: 启用额外的警告信息
# -Werror: 将所有警告视为错误
# -Wno-unused: 禁用未使用变量的警告
# -Wno-deprecated-declarations: 禁用弃用声明的警告
# -g: 生成调试信息
# -O3: 启用高级别的优化
set(CMAKE_CXX_FLAGS "$ENV{CXXFLAGS} -rdynamic -std=c++11 -Wall -Wextra -Werror -Wno-unused -Wno-deprecated-declarations -g -O0")

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/src)

# 设置LIB_SRC变量，包含库的源文件
set(LIB_SRC 
        src/log.cc
        src/util.cc    
        src/config.cc
    )

# 生成动态库
add_library(sylar SHARED ${LIB_SRC})
# 链接 yaml-cpp 到 sylar 库
target_link_libraries(sylar yaml-cpp)

# 生成可执行文件
add_executable(test_log tests/test_log.cc)
# 让test依赖sylar库，确保在编译test之前先编译sylar
add_dependencies(test_log sylar)
# 链接sylar库到test可执行文件
target_link_libraries(test_log sylar)

add_executable(test_config tests/test_config.cc)
add_dependencies(test_config sylar)
target_link_libraries(test_config sylar yaml-cpp)



# 设置输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 设置库文件输出目录
set(LIBRARY_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/lib)