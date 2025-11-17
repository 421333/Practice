#ifndef CONNECTION_POOL_H
#define CONNECTION_POOL_H

#include <mysql/mysql.h>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <string>
#include <memory>

class ConnectionPool {
public:
    // 获取连接池单例
    static ConnectionPool* getInstance();
    
    // 初始化连接池
    bool init(const std::string& host, 
              const std::string& user, 
              const std::string& password, 
              const std::string& database, 
              unsigned int port = 3306,
              int minSize = 5,
              int maxSize = 10);
    
    // 获取一个数据库连接
    MYSQL* getConnection();
    
    // 归还连接到连接池
    void releaseConnection(MYSQL* conn);
    
    // 获取当前空闲连接数
    int getFreeConnCount();
    
    // 销毁连接池
    void destroyPool();
    
    ~ConnectionPool();

private:
    ConnectionPool();
    ConnectionPool(const ConnectionPool&) = delete;
    ConnectionPool& operator=(const ConnectionPool&) = delete;
    
    // 创建一个新的数据库连接
    MYSQL* createConnection();

private:
    std::string host_;
    std::string user_;
    std::string password_;
    std::string database_;
    unsigned int port_;
    
    int minSize_;  // 最小连接数
    int maxSize_;  // 最大连接数
    int currentSize_;  // 当前连接总数
    
    std::queue<MYSQL*> connQueue_;  // 连接队列
    std::mutex mutex_;
    std::condition_variable cv_;
    bool initialized_;
};

// RAII方式管理连接
class ConnectionRAII {
public:
    ConnectionRAII(ConnectionPool* pool) : pool_(pool), conn_(nullptr) {
        if (pool_) {
            conn_ = pool_->getConnection();
        }
    }
    
    ~ConnectionRAII() {
        if (pool_ && conn_) {
            pool_->releaseConnection(conn_);
        }
    }
    
    MYSQL* getConnection() { return conn_; }

private:
    ConnectionPool* pool_;
    MYSQL* conn_;
};

#endif // CONNECTION_POOL_H

