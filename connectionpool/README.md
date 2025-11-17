# MySQL 连接池 (C++ 实现)

这是一个简单的 MySQL 连接池实现，支持多线程环境下的连接管理。

## 功能特性

- **单例模式**：确保全局只有一个连接池实例
- **连接复用**：避免频繁创建和销毁连接
- **线程安全**：使用互斥锁和条件变量保证线程安全
- **动态扩展**：支持在最小和最大连接数之间动态调整
- **连接检测**：自动检测和重建失效的连接
- **RAII管理**：提供 ConnectionRAII 类自动管理连接的获取和释放

## 依赖

- MySQL Client Library (libmysqlclient-dev)
- C++11 或更高版本
- pthread

## 安装依赖

### Ubuntu/Debian
```bash
sudo apt-get install libmysqlclient-dev
```

### CentOS/RHEL
```bash
sudo yum install mysql-devel
```

## 编译


### 使用 CMake
```bash
mkdir build
cd build
cmake ..
make
```

## 使用示例

```cpp
#include "connection_pool.h"

int main() {
    // 获取连接池实例
    ConnectionPool* pool = ConnectionPool::getInstance();
    
    // 初始化连接池
    // 参数：host, user, password, database, port, minSize, maxSize
    pool->init("localhost", "root", "password", "test", 3306, 5, 10);
    
    // 方式1：手动获取和释放连接
    MYSQL* conn = pool->getConnection();
    if (conn) {
        mysql_query(conn, "SELECT * FROM users");
        // ... 处理结果
        pool->releaseConnection(conn);
    }
    
    // 方式2：使用RAII自动管理（推荐）
    {
        ConnectionRAII connRAII(pool);
        MYSQL* conn = connRAII.getConnection();
        if (conn) {
            mysql_query(conn, "SELECT * FROM users");
            // ... 处理结果
        }
        // 离开作用域自动归还连接
    }
    
    // 程序结束时销毁连接池（可选，析构时会自动执行）
    pool->destroyPool();
    
    return 0;
}
```

## 运行

修改 `main.cpp` 中的数据库连接参数后运行：

```bash
./bin/connection_pool
```

## 配置参数

- **host**: MySQL 服务器地址
- **user**: 数据库用户名
- **password**: 数据库密码
- **database**: 数据库名称
- **port**: MySQL 端口（默认 3306）
- **minSize**: 最小连接数（默认 5）
- **maxSize**: 最大连接数（默认 10）

## 注意事项

1. 使用前需要先初始化连接池
2. 推荐使用 ConnectionRAII 来自动管理连接
3. 确保 MySQL 服务器正在运行
4. 连接参数需要根据实际环境修改
5. 连接池是单例，全局共享

## 改进建议

这是一个简单的实现，生产环境中可以考虑以下改进：

- 添加连接空闲超时机制
- 添加连接健康检查定时任务
- 添加更详细的日志和监控
- 支持配置文件读取参数
- 添加连接池统计信息（总连接数、空闲连接数、活跃连接数等）
- 添加最大等待时间，避免无限等待

