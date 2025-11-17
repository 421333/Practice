#include "connection_pool.h"
#include <iostream>

ConnectionPool::ConnectionPool() 
    : port_(3306), minSize_(5), maxSize_(10), currentSize_(0), initialized_(false) {
}

ConnectionPool::~ConnectionPool() {
    destroyPool();
}

ConnectionPool* ConnectionPool::getInstance() {
    static ConnectionPool pool;
    return &pool;
}

bool ConnectionPool::init(const std::string& host, 
                          const std::string& user, 
                          const std::string& password, 
                          const std::string& database, 
                          unsigned int port,
                          int minSize,
                          int maxSize) {
    if (initialized_) {
        std::cerr << "ConnectionPool already initialized!" << std::endl;
        return false;
    }
    
    host_ = host;
    user_ = user;
    password_ = password;
    database_ = database;
    port_ = port;
    minSize_ = minSize;
    maxSize_ = maxSize;
    
    // 创建最小数量的连接
    for (int i = 0; i < minSize_; ++i) {
        MYSQL* conn = createConnection();
        if (conn) {
            connQueue_.push(conn);
            currentSize_++;
        } else {
            std::cerr << "Failed to create connection " << i << std::endl;
            destroyPool();
            return false;
        }
    }
    
    initialized_ = true;
    std::cout << "ConnectionPool initialized with " << currentSize_ << " connections" << std::endl;
    return true;
}

MYSQL* ConnectionPool::createConnection() {
    MYSQL* conn = mysql_init(nullptr);
    if (!conn) {
        std::cerr << "mysql_init failed!" << std::endl;
        return nullptr;
    }
    
    // 设置连接超时
    unsigned int timeout = 3;
    mysql_options(conn, MYSQL_OPT_CONNECT_TIMEOUT, &timeout);
    
    // 建立连接
    if (!mysql_real_connect(conn, host_.c_str(), user_.c_str(), 
                           password_.c_str(), database_.c_str(), 
                           port_, nullptr, 0)) {
        std::cerr << "mysql_real_connect failed: " << mysql_error(conn) << std::endl;
        mysql_close(conn);
        return nullptr;
    }
    
    // 设置字符集
    mysql_set_character_set(conn, "utf8");
    
    return conn;
}

MYSQL* ConnectionPool::getConnection() {
    std::unique_lock<std::mutex> lock(mutex_);
    
    // 等待直到有可用连接
    while (connQueue_.empty() && currentSize_ >= maxSize_) {
        cv_.wait(lock);
    }
    
    MYSQL* conn = nullptr;
    
    if (!connQueue_.empty()) {
        // 从队列中取出一个连接
        conn = connQueue_.front();
        connQueue_.pop();
        
        // 检查连接是否有效
        if (mysql_ping(conn) != 0) {
            std::cerr << "Connection is invalid, recreating..." << std::endl;
            mysql_close(conn);
            conn = createConnection();
            if (!conn) {
                currentSize_--;
            }
        }
    } else if (currentSize_ < maxSize_) {
        // 创建新连接
        conn = createConnection();
        if (conn) {
            currentSize_++;
        }
    }
    
    return conn;
}

void ConnectionPool::releaseConnection(MYSQL* conn) {
    if (!conn) {
        return;
    }
    
    std::unique_lock<std::mutex> lock(mutex_);
    connQueue_.push(conn);
    cv_.notify_one();
}

int ConnectionPool::getFreeConnCount() {
    std::unique_lock<std::mutex> lock(mutex_);
    return connQueue_.size();
}

void ConnectionPool::destroyPool() {
    std::unique_lock<std::mutex> lock(mutex_);
    
    while (!connQueue_.empty()) {
        MYSQL* conn = connQueue_.front();
        connQueue_.pop();
        mysql_close(conn);
    }
    
    currentSize_ = 0;
    initialized_ = false;
    std::cout << "ConnectionPool destroyed" << std::endl;
}

