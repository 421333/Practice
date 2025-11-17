#include "util.h"

/*
这两种方法获取线程ID有以下主要区别：

## 1. **`syscall(SYS_gettid)`** - Linux系统调用

- **平台特定**：仅在Linux系统上可用
- **返回类型**：`pid_t`（整数类型）
- **含义**：返回内核级别的线程ID（TID），在整个系统范围内唯一
- **用途**：可以直接用于系统工具（如 `top`、`ps`、`gdb` 等）和日志记录
- **示例**：
```cpp
pid_t tid = syscall(SYS_gettid);  // 返回如 12345
```

## 2. **`std::this_thread::get_id()`** - C++标准库

- **跨平台**：C++11标准，可在所有支持C++11的平台使用
- **返回类型**：`std::thread::id`（不透明类型，不能直接当整数用）
- **含义**：C++运行时库的线程标识符，仅保证在当前进程内唯一
- **用途**：用于C++程序内部的线程比较和管理
- **示例**：
```cpp
auto tid = std::this_thread::get_id();  // 不能直接打印为数字
std::cout << tid << std::endl;          // 需要通过流输出
```

## 实际使用场景

**使用 `syscall(SYS_gettid)` 的情况**：
- 需要在日志中记录可读的整数线程ID
- 需要与系统工具配合调试
- 需要跨进程识别线程

**使用 `std::this_thread::get_id()` 的情况**：
- 编写跨平台代码
- 只需要在程序内部比较线程是否相同
- 使用C++标准库的线程管理功能

从您当前查看的 `util.cc` 文件来看，如果是在实现日志系统的线程ID获取功能，通常会选择 `syscall(SYS_gettid)` 以获得更直观的数字ID用于日志输出。
*/ 

namespace sylar
{
    pid_t getThreadId()
    {
        return syscall(SYS_gettid);
    }
    
    uint32_t getFiberId()
    {
        return 0;
    }
}

