#include <iostream>
#include <map>
#include <string>
#include <thread>
#include <vector>
#include <shared_mutex> // 关键头文件
#include <chrono>
#include <mutex>

// --- 共享资源 ---
std::map<std::string, std::string> g_config;
std::shared_mutex g_config_mutex; // 定义一个读写锁来保护 g_config

// --- 读操作 ---
void read_config(const std::string& key) {
    // 使用 shared_lock 来获取读锁
    std::shared_lock<std::shared_mutex> lock(g_config_mutex);
    // 在 lock 的作用域内，我们安全地持有了读锁
    // 其他读线程也可以同时进入，但写线程会被阻塞

    std::cout << "[" << std::this_thread::get_id() << "] Trying to read key: " << key << std::endl;
    try {
        std::string value = g_config.at(key);
        std::cout << "[" << std::this_thread::get_id() << "] Read value: " << value << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "[" << std::this_thread::get_id() << "] Key not found." << std::endl;
    }
    // 当函数结束时，lock 会被销毁，自动释放读锁
}

// --- 写操作 ---
void write_config(const std::string& key, const std::string& value) {
    // 使用 unique_lock (或 lock_guard) 来获取写锁
    std::unique_lock<std::shared_mutex> lock(g_config_mutex);
    // 在 lock 的作用域内，我们安全地持有了写锁
    // 此时，任何其他线程（读或写）都必须等待

    std::cout << "[" << std::this_thread::get_id() << "] Writing data: " << key << " = " << value << "..." << std::endl;
    g_config[key] = value;
    std::this_thread::sleep_for(std::chrono::milliseconds(100)); // 模拟耗时操作
    std::cout << "[" << std::this_thread::get_id() << "] Write complete." << std::endl;
    // 当函数结束时，lock 会被销毁，自动释放写锁
}

int main() {
    // 初始配置
    g_config["version"] = "1.0";

    std::vector<std::thread> threads;

    // 创建5个读线程
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(read_config, "version");
    }

    // 创建2个写线程
    threads.emplace_back(write_config, "version", "2.0");
    threads.emplace_back(write_config, "user", "admin");

    for (auto& t : threads) {
        t.join();
    }

    return 0;
}