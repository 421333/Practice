#include "connection_pool.h"
#include <iostream>
#include <thread>
#include <vector>

void testQuery(int threadId) {
    ConnectionPool* pool = ConnectionPool::getInstance();
    
    // 使用RAII方式自动管理连接
    ConnectionRAII connRAII(pool);
    MYSQL* conn = connRAII.getConnection();
    
    if (!conn) {
        std::cerr << "Thread " << threadId << " failed to get connection" << std::endl;
        return;
    }
    
    std::cout << "Thread " << threadId << " got connection" << std::endl;
    
    // 执行查询
    if (mysql_query(conn, "SELECT DATABASE()") == 0) {
        MYSQL_RES* result = mysql_store_result(conn);
        if (result) {
            MYSQL_ROW row;
            while ((row = mysql_fetch_row(result))) {
                std::cout << "Thread " << threadId << " - Current database: " 
                          << (row[0] ? row[0] : "NULL") << std::endl;
            }
            mysql_free_result(result);
        }
    } else {
        std::cerr << "Thread " << threadId << " query failed: " 
                  << mysql_error(conn) << std::endl;
    }
    
    // 模拟一些工作
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    std::cout << "Thread " << threadId << " releasing connection" << std::endl;
    // 连接会在connRAII析构时自动归还
}

int main() {
    ConnectionPool* pool = ConnectionPool::getInstance();
    
    // 初始化连接池
    // 请修改下面的参数为你的MySQL配置
    if (!pool->init("localhost", "root", "password", "test", 3306, 3, 10)) {
        std::cerr << "Failed to initialize connection pool" << std::endl;
        return 1;
    }
    
    std::cout << "Free connections: " << pool->getFreeConnCount() << std::endl;
    
    // 测试单个连接
    std::cout << "\n=== Testing single connection ===" << std::endl;
    {
        ConnectionRAII connRAII(pool);
        MYSQL* conn = connRAII.getConnection();
        
        if (conn) {
            std::cout << "Successfully got connection" << std::endl;
            
            // 执行简单查询
            if (mysql_query(conn, "SELECT VERSION()") == 0) {
                MYSQL_RES* result = mysql_store_result(conn);
                if (result) {
                    MYSQL_ROW row;
                    while ((row = mysql_fetch_row(result))) {
                        std::cout << "MySQL version: " << row[0] << std::endl;
                    }
                    mysql_free_result(result);
                }
            }
        }
        // 连接会自动归还
    }
    
    std::cout << "Free connections: " << pool->getFreeConnCount() << std::endl;
    
    // 测试多线程
    std::cout << "\n=== Testing multi-threaded connections ===" << std::endl;
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(testQuery, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "\nFree connections: " << pool->getFreeConnCount() << std::endl;
    
    // 销毁连接池
    pool->destroyPool();
    
    return 0;
}

