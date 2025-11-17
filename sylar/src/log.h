// log.h
#ifndef __SYLAR_LOG_H__
#define __SYLAR_LOG_H__

#include <string>
#include <memory>
#include <list>
#include <fstream>
#include <vector>
#include <sstream>
#include <cstdint> // 推荐使用 <cstdint> 来保证整数类型在不同平台的一致性
#include <map>
#include "singleton.h"
#include "util.h"

#define SYLAR_LOG_LEVEL(logger, level)                                                                                                       \
    if (logger->getLevel() <= level)                                                                                                         \
    sylar::LogEventWrap(                                                                                                                     \
        sylar::LogEvent::ptr(new sylar::LogEvent(logger, level, __FILE__, __LINE__, 0, sylar::getThreadId(), sylar::getFiberId(), time(0)))) \
        .getSS()

#define SYLAR_LOG_DEBUG(logger) SYLAR_LOG_LEVEL(logger, sylar::LogLevel::DEBUG)
#define SYLAR_LOG_INFO(logger) SYLAR_LOG_LEVEL(logger, sylar::LogLevel::INFO)
#define SYLAR_LOG_WARN(logger) SYLAR_LOG_LEVEL(logger, sylar::LogLevel::WARN)
#define SYLAR_LOG_ERROR(logger) SYLAR_LOG_LEVEL(logger, sylar::LogLevel::ERROR)
#define SYLAR_LOG_FATAL(logger) SYLAR_LOG_LEVEL(logger, sylar::LogLevel::FATAL)

#define SYLAR_LOG_FMT_LEVEL(logger, level, fmt, ...)                                                                                         \
    if (logger->getLevel() <= level)                                                                                                         \
    sylar::LogEventWrap(                                                                                                                     \
        sylar::LogEvent::ptr(new sylar::LogEvent(logger, level, __FILE__, __LINE__, 0, sylar::getThreadId(), sylar::getFiberId(), time(0)))) \
        .getEvent()                                                                                                                        \
        ->format(fmt, __VA_ARGS__)

#define SYLAR_LOG_FMT_DEBUG(logger, fmt, ...) SYLAR_LOG_FMT_LEVEL(logger, sylar::LogLevel::DEBUG, fmt, __VA_ARGS__)
#define SYLAR_LOG_FMT_INFO(logger, fmt, ...) SYLAR_LOG_FMT_LEVEL(logger, sylar::LogLevel::INFO, fmt, __VA_ARGS__)
#define SYLAR_LOG_FMT_WARN(logger, fmt, ...) SYLAR_LOG_FMT_LEVEL(logger, sylar::LogLevel::WARN, fmt, __VA_ARGS__)
#define SYLAR_LOG_FMT_ERROR(logger, fmt, ...) SYLAR_LOG_FMT_LEVEL(logger, sylar::LogLevel::ERROR, fmt, __VA_ARGS__)  
#define SYLAR_LOG_FMT_FATAL(logger, fmt, ...) SYLAR_LOG_FMT_LEVEL(logger, sylar::LogLevel::FATAL, fmt, __VA_ARGS__)

#define SYLAR_ROOT_LOG() sylar::LoggerMgr::getInstance()->getRoot()
#define SYLAR_LOG_NAME(name) sylar::LoggerMgr::getInstance()->getLogger(name)


namespace sylar
{
    // 前置声明 Logger 类，避免循环引用
    class Logger;
    class LogManager;

    /**
     * @brief 日志级别
     */
    class LogLevel
    {
    public:
        enum Level
        {
            UNKNOW = 0, // 注意原始代码此处为 UNKNOW
            DEBUG = 1,
            INFO = 2,
            WARN = 3,
            ERROR = 4,
            FATAL = 5
        };

        /**
         * @brief 将日志级别转换为字符串
         */
        static const char *toString(LogLevel::Level level);
        static LogLevel::Level FromString(const std::string& str);
    };

    /**
     * @brief 日志事件，封装单条日志的所有上下文信息
     */
    class LogEvent
    {
    public:
        using ptr = std::shared_ptr<LogEvent>;

        LogEvent(std::shared_ptr<Logger> logger, LogLevel::Level level, const char *file, uint32_t line, uint32_t elapse,
                 uint32_t thread_id, uint32_t fiber_id, uint64_t time);

        const char *getFile() const { return m_file; }
        uint32_t getLine() const { return m_line; }
        uint32_t getElapse() const { return m_elapse; }
        uint32_t getThreadId() const { return m_threadId; }
        uint32_t getFiberId() const { return m_fiberId; }
        uint64_t getTime() const { return m_time; }
        // 注意：原始函数为 const std::string getContent()，返回的是一个拷贝
        const std::string getContent() const { return m_ss.str(); }
        std::shared_ptr<Logger> getLogger() const { return m_logger; }
        LogLevel::Level getLevel() const { return m_level; }

        /**
         * @brief 返回日志内容的字符串流，用于写入日志内容
         */
        std::stringstream &getSS() { return m_ss; }

        void format(const char *fmt, ...);
        void format(const char *fmt, va_list al);

    private:
        const char *m_file = nullptr; // 文件名
        uint32_t m_line = 0;          // 行号
        uint32_t m_elapse = 0;        // 程序启动到现在的毫秒数
        uint32_t m_threadId = 0;      // 线程id
        uint32_t m_fiberId = 0;       // 协程id
        uint64_t m_time = 0;          // 时间戳
        std::stringstream m_ss;       // 日志内容流

        std::shared_ptr<Logger> m_logger;
        LogLevel::Level m_level;
    };

    class LogEventWrap
    {
    public:
        LogEventWrap(LogEvent::ptr event);
        ~LogEventWrap();

        std::stringstream &getSS();
        LogEvent::ptr getEvent() const { return m_event; }

    private:
        LogEvent::ptr m_event;
    };

    /**
     * @brief 日志格式化器
     */
    class LogFormatter
    {
    public:
        using ptr = std::shared_ptr<LogFormatter>;

        /**
         * @brief 构造函数，传入格式化模板
         * @param pattern 格式模板，例如 "%d [%p] <%f:%l> %m %n"
         */
        LogFormatter(std::string pattern);

        /**
         * @brief 格式化日志事件，返回格式化后的字符串
         */
        std::string format(std::shared_ptr<Logger> logger, LogLevel::Level level, LogEvent::ptr event);



    public:
        /**
         * @brief 格式化模板中的一个解析项 (策略模式中的抽象策略)
         */
        class FormatterItem
        {
        public:
            using ptr = std::shared_ptr<FormatterItem>;
            virtual ~FormatterItem() {}
            // 注意：原始函数签名为 void format(std::shared_ptr<Logger> logger, LogLevel::Level level, std::ostream &os, LogEvent::ptr event)
            virtual void format(std::shared_ptr<Logger> logger, LogLevel::Level level, std::ostream &os, LogEvent::ptr event) = 0;
        };

        /**
         * @brief 解析格式化模板字符串的内部方法
         */
        void init();

        bool isError() const { return m_error; }

        std::string getPattern() const { return m_pattern; }

    private:
        std::string m_pattern;
        std::vector<FormatterItem::ptr> m_items;
        bool m_error = false;
    };

    /**
     * @brief 日志输出目标 (Appender) 的抽象基类
     */
    class LogAppender
    {
    public:
        using ptr = std::shared_ptr<LogAppender>;

        virtual ~LogAppender() {}

        /**
         * @brief 纯虚函数，子类必须实现具体的日志写入操作
         */
        virtual void log(std::shared_ptr<Logger> logger, LogLevel::Level level, LogEvent::ptr event) = 0;
        virtual std::string toYamlString() = 0;

        void setFormatter(LogFormatter::ptr formatter) { m_formatter = formatter; }
        LogFormatter::ptr getFormatter() { return m_formatter; }

        void setLevel(LogLevel::Level level) { m_level = level; }
        LogLevel::Level getLevel() const { return m_level; }

    protected:
        // 原始代码中为 protected，保持一致
        LogLevel::Level m_level = LogLevel::DEBUG;
        LogFormatter::ptr m_formatter;
    };

    /**
     * @brief 日志器，用户直接使用的核心类
     * @details 继承 std::enable_shared_from_this 是为了能在类成员函数中安全地获取自身的 shared_ptr
     */
    class Logger : public std::enable_shared_from_this<Logger>
    {
    public:
        using ptr = std::shared_ptr<Logger>;

        Logger(const std::string name = "root");

        // 过滤日志事件，遍历m_appenders，让每个appender进行log日志记录
        void log(LogLevel::Level level, LogEvent::ptr event);
        std::string toYamlString() const;

        // 设置对应的日志级别，并调用上面的log方法
        void debug(LogEvent::ptr event);
        void info(LogEvent::ptr event);
        void warn(LogEvent::ptr event);
        void error(LogEvent::ptr event);
        void fatal(LogEvent::ptr event);

        // 添加删除appender
        void addAppender(LogAppender::ptr appender);
        void delAppender(LogAppender::ptr appender);
        void clearAppenders();

        // 成员变量的setter getter
        std::string getName() const { return m_name; }
        LogLevel::Level getLevel() { return m_level; }
        void setLevel(LogLevel::Level level) { m_level = level; }
        void setName(const std::string &name) { m_name = name; }
        void setFormatter(LogFormatter::ptr formatter);
        void setFormatter(const std::string& pattern);
        LogFormatter::ptr getFormatter() { return m_formatter; }
    private:
        friend class LogManager;
    private:
        std::string m_name;
        LogLevel::Level m_level;
        std::list<LogAppender::ptr> m_appenders; // Appender 集合
        // 原始代码中 Logger 自身没有 m_formatter，添加 appender 时才设置 formatter
        // 但根据 Logger 构造函数，它创建了一个 formatter，应为成员变量
        LogFormatter::ptr m_formatter;
        Logger::ptr m_root;
    };

    /**
     * @brief 输出到控制台的 Appender
     */
    class StdoutLogAppender : public LogAppender
    {
    public:
        using ptr = std::shared_ptr<StdoutLogAppender>;
        void log(Logger::ptr logger, LogLevel::Level level, LogEvent::ptr event) override;
        std::string toYamlString() override;
    };

    /**
     * @brief 输出到文件的 Appender
     */
    class FileLogAppender : public LogAppender
    {
    public:
        using ptr = std::shared_ptr<FileLogAppender>;
        FileLogAppender(const std::string filename);
        void log(Logger::ptr logger, LogLevel::Level level, LogEvent::ptr event) override;  
        std::string toYamlString() override;

        /**
         * @brief 重新打开日志文件
         * @return 是否成功
         */
        bool reopen();

    private:
        std::string m_filename;
        // 原始代码中为 m_ofstream，保持一致
        std::ofstream m_ofstream;
    };


    class LogManager
    {
    public:
        LogManager();
        Logger::ptr getLogger(const std::string& name);
        void init();
        Logger::ptr getRoot() const { return m_root; }
        std::string toYamlString() const;
    private:
        std::map<std::string, sylar::Logger::ptr> m_loggers;
        Logger::ptr m_root;
    };

    // 构造单例类的别名，方便使用
    using LoggerMgr = sylar::Singleton<LogManager>;

} // namespace sylar

#endif // __SYLAR_LOG_H__