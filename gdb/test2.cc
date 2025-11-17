#include <iostream>
#include <thread>
#include <vector>
#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <unistd.h> // for sleep

// 日志消息结构体
struct LogMessage {
    enum Level { INFO, WARNING, ERROR };
    Level level;
    const char* content; // 日志内容
};

// 异步日志类
class AsyncLogger {
public:
    AsyncLogger() : done_(false) {}

    // 启动日志线程
    void start() {
        logger_thread_ = std::thread(&AsyncLogger::process_queue, this);
    }

    // 停止日志线程
    void stop() {
        {
            std::unique_lock<std::mutex> lock(mtx_);
            done_ = true;
        }
        cv_.notify_one();
        if (logger_thread_.joinable()) {
            logger_thread_.join();
        }
    }

    // 业务线程调用的日志接口
    void log(LogMessage::Level level, const char* message) {
        {
            std::unique_lock<std::mutex> lock(mtx_);
            message_queue_.push({level, message});
        }
        cv_.notify_one();
    }

private:
    // 日志线程的主函数
    void process_queue() {
        while (true) {
            std::unique_lock<std::mutex> lock(mtx_);
            // 当队列为空且没有停止信号时，等待
            cv_.wait(lock, [this] { return !message_queue_.empty() || done_; });

            if (!message_queue_.empty()) {
                LogMessage msg = message_queue_.front();
                message_queue_.pop();
                lock.unlock(); // 尽早释放锁，让业务线程可以继续写日志

                // 模拟写入日志到文件或控制台的 I/O 操作
                write_log(msg);
            } else if (done_) {
                // 收到停止信号且队列已空，退出
                break;
            }
        }
        std::cout << "[Logger Thread] Exiting." << std::endl;
    }

    void write_log(const LogMessage& msg) {
        // 模拟延时
        usleep(1000); 

        // 崩溃很可能发生在这里！
        printf("[Log] Level: %d, Content: %s\n", msg.level, msg.content);
    }

    bool done_;
    std::thread logger_thread_;
    std::queue<LogMessage> message_queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
};

// 模拟一个业务模块
void business_logic(int thread_id, AsyncLogger* logger) {
    for (int i = 0; i < 10; ++i) {
        // 为了构造 Bug，我们在循环内部创建 string
        std::string log_content = "This is log entry #" + std::to_string(i) 
                                + " from business thread " + std::to_string(thread_id);
        
        // 关键点：我们传递了一个指向局部变量内存的指针
        logger->log(LogMessage::INFO, log_content.c_str());
        
        // 每次循环后，log_content 字符串对象被销毁
    }
}

int main() {
    AsyncLogger logger;
    logger.start();

    std::vector<std::thread> business_threads;
    std::cout << "Starting 5 business threads..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        business_threads.emplace_back(business_logic, i + 1, &logger);
    }

    for (auto& t : business_threads) {
        t.join();
    }
    
    // 等待一小会儿，确保日志线程有时间处理完所有消息
    std::this_thread::sleep_for(std::chrono::seconds(1));

    logger.stop();
    
    std::cout << "Main thread finished." << std::endl;
    return 0;
}