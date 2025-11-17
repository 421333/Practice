#include "log.h"
#include <map>
#include <functional>
#include <iostream>
#include <ctime>
#include <string>
#include <tuple>
#include <cctype> // for isalpha
#include <stdarg.h> // for va_start, va_end
#include <vector>
#include "config.h"
#include "yaml-cpp/node/node.h"
#include "yaml-cpp/node/parse.h"

namespace sylar
{

    // ============================= LogLevel 实现 =============================

    const char *LogLevel::toString(LogLevel::Level level)
    {
        switch (level)
        {
#define XX(name)         \
    case LogLevel::name: \
        return #name;    \
        break; // break 是多余的，但保持原样
            XX(DEBUG);
            XX(INFO);
            XX(WARN);
            XX(ERROR);
            XX(FATAL);
#undef XX

        default:
            return "UNKNOW";
        }
    }

    LogLevel::Level LogLevel::FromString(const std::string& str){
        std::string lower_str = str;
        std::transform(lower_str.begin(), lower_str.end(), lower_str.begin(), ::tolower);

        if(lower_str == "debug"){
            return LogLevel::DEBUG;
        }else if(lower_str == "info"){
            return LogLevel::INFO;
        }else if(lower_str == "warn"){
            return LogLevel::WARN;
        }else if(lower_str == "error"){
            return LogLevel::ERROR;
        }else if(lower_str == "fatal"){
            return LogLevel::FATAL;
        }else{
            return LogLevel::UNKNOW;
        }
    }

    // ============================= LogEvent 实现 =============================

    LogEvent::LogEvent(std::shared_ptr<Logger> logger,LogLevel::Level level,  const char *file, uint32_t line, uint32_t elapse,
                       uint32_t thread_id, uint32_t fiber_id, uint64_t time)
        : m_file(file),
        m_line(line),
        m_elapse(elapse),
        m_threadId(thread_id),
        m_fiberId(fiber_id),
        m_time(time),
        m_logger(logger),
        m_level(level)
    {
    }

    void LogEvent::format(const char *fmt, ...)
    {
        va_list al;
        va_start(al, fmt);
        format(fmt, al);
        va_end(al);
    }

    void LogEvent::format(const char *fmt, va_list al)
    {
        char *buf = nullptr;
        int len = vasprintf(&buf, fmt, al);
        if (len != -1)
        {
            m_ss << std::string(buf, len);
            free(buf);
        }
    }

    // ============================= LogEventWrap 实现 =============================

    LogEventWrap::LogEventWrap(LogEvent::ptr event)
        : m_event(event)
    {

    }

    LogEventWrap::~LogEventWrap()
    {
        if(m_event)
        {
            m_event->getLogger()->log(m_event->getLevel(), m_event);
        }
    }

    std::stringstream &LogEventWrap::getSS()
    {
        return m_event->getSS();
    }


    // ============================= Logger 实现 =============================

    Logger::Logger(const std::string name)
        : m_name(name), m_level(LogLevel::DEBUG)
    {
        // 创建一个默认的格式化器。 时间{格式化为 年-月-日 时:分:秒} 制表符 协程ID 制表符 [日志级别] 制表符 [日志名称] 制表符 <文件名:行号> 制表符 日志内容 换行
        m_formatter.reset(new LogFormatter("%d{%Y-%m-%d %H:%M:%S}%T%t%T%F%T[%p]%T[%c]%T<%f:%l>%T%m%n"));
    }

    void Logger::addAppender(LogAppender::ptr appender)
    {
        if (!appender->getFormatter())
        {
            // 如果 Appender 没有自己的格式化器，则使用 Logger 的默认格式化器
            appender->setFormatter(m_formatter);
        }
        m_appenders.push_back(appender);
    }

    void Logger::delAppender(LogAppender::ptr appender)
    {
        for (auto it = m_appenders.begin(); it != m_appenders.end(); ++it)
        {
            if (*it == appender)
            {
                m_appenders.erase(it);
                break; // 找到并删除后即可退出，避免迭代器失效
            }
        }
    }

    void Logger::clearAppenders()
    {
        m_appenders.clear();
    }

    void Logger::log(LogLevel::Level level, LogEvent::ptr event)
    {
        // 只有当日志事件的级别高于或等于 Logger 设定的级别时，才进行处理
        if (level >= m_level)
        {
            auto self = shared_from_this();
            if(!m_appenders.empty()){
                for (auto &appender : m_appenders)
                {
                    // 将日志事件分发给所有绑定的 Appender
                    appender->log(self, level, event);
                }
            }else if(m_root){
                m_root->log(level, event);
            }
        }
    }

    std::string Logger::toYamlString() const
    {
        YAML::Node node;
        node["name"] = m_name;
        node["level"] = sylar::LogLevel::toString(m_level);
        if(m_formatter){
            node["formatter"] = m_formatter->getPattern();
        }
        for(auto& a : m_appenders){
            node["appenders"].push_back(YAML::Load(a->toYamlString()));
        }
        std::stringstream ss;
        ss << node;
        return ss.str();
    }

    void Logger::setFormatter(LogFormatter::ptr formatter){
        m_formatter = formatter;
    }

    void Logger::setFormatter(const std::string& pattern){
        LogFormatter::ptr new_formatter(new LogFormatter(pattern));
        if(new_formatter->isError()){
            std::cout << "Logger setFormatter name=" << m_name << " pattern=" << pattern << " error return" << std::endl;
            return;
        }
        setFormatter(new_formatter);
    }


    // 各种级别的日志记录函数，最终都调用核心的 log 方法
    void Logger::debug(LogEvent::ptr event) { log(LogLevel::DEBUG, event); }
    void Logger::info(LogEvent::ptr event) { log(LogLevel::INFO, event); }
    void Logger::warn(LogEvent::ptr event) { log(LogLevel::WARN, event); }
    void Logger::error(LogEvent::ptr event) { log(LogLevel::ERROR, event); }
    void Logger::fatal(LogEvent::ptr event) { log(LogLevel::FATAL, event); }

    // ========================== LogAppender 实现 ==========================

    void StdoutLogAppender::log(Logger::ptr logger, LogLevel::Level level, LogEvent::ptr event)
    {
        if (level >= m_level)
        {
            // 使用 m_formatter 将日志事件格式化为字符串，并输出到标准输出
            std::cout << m_formatter->format(logger, level, event);
        }
    }

    std::string StdoutLogAppender::toYamlString()
    {
        YAML::Node node;
        node["type"] = "StdoutLogAppender";
        node["level"] = sylar::LogLevel::toString(m_level);
        if(m_formatter){
            node["formatter"] = m_formatter->getPattern();
        }
        std::stringstream ss;
        ss << node;
        return ss.str();
    }

    FileLogAppender::FileLogAppender(const std::string filename)
        : m_filename(filename)
    {
        reopen();
    }

    void FileLogAppender::log(Logger::ptr logger, LogLevel::Level level, LogEvent::ptr event)
    {
        if (level >= m_level)
        {
            // 将格式化后的日志写入文件流
            m_ofstream << m_formatter->format(logger, level, event);
        }
    }

    std::string FileLogAppender::toYamlString()
    {
        YAML::Node node;
        node["type"] = "FileLogAppender";
        node["file"] = m_filename;
        node["level"] = sylar::LogLevel::toString(m_level);
        if(m_formatter){
            node["formatter"] = m_formatter->getPattern();
        }
     
        std::stringstream ss;
        ss << node;
        return ss.str();
    }

    bool FileLogAppender::reopen()
    {
        if (m_ofstream) // 检查流对象是否已关联文件
        {
            m_ofstream.close();
        }
        m_ofstream.open(m_filename, std::ios::app);
        // 使用 !! 将流对象的状态转换为 bool 值 (true/false)
        return !!m_ofstream;
    }

    // ========================== LogFormatter 实现 ==========================

    LogFormatter::LogFormatter(std::string pattern)
        : m_pattern(pattern)
    {
        init();
    }

    std::string LogFormatter::format(std::shared_ptr<Logger> logger, LogLevel::Level level, LogEvent::ptr event)
    {
        std::stringstream ss;
        for (auto &item : m_items)
        {
            item->format(logger, level, ss, event);
        }
        return ss.str();
    }

    // 将所有具体的 FormatItem 实现放在 LogFormatter 的源文件内，作为其实现细节
    // static 关键字只能用于修饰函数和变量，但不能用于修饰 class 或 struct 类型。而匿名 namespace 可以包含任何东西：变量、函数、类、结构体、模板等等。
    // 现代 C++ 的推荐做法：在现代 C++ 中，当你想让某些东西只在当前编译单元（.cc 文件）内可见时，首选使用匿名 namespace 而不是 static
    // 像 MessageFormatItem, LevelFormatItem, DateTimeFormatItem 这些类，它们是 LogFormatter 用来完成工作的“内部零件”。日志库的使用者（其他模块的开发者）完全不需要，也不应该知道这些零件的存在。
    namespace
    {
        class MessageFormatItem : public LogFormatter::FormatterItem
        {
        public:
            MessageFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getContent();
            }
        };

        class LevelFormatItem : public LogFormatter::FormatterItem
        {
        public:
            LevelFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level level, std::ostream &os, LogEvent::ptr) override
            {
                os << LogLevel::toString(level);
            }
        };

        class ElapseFormatItem : public LogFormatter::FormatterItem
        {
        public:
            ElapseFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getElapse();
            }
        };

        class NameFormatItem : public LogFormatter::FormatterItem
        {
        public:
            NameFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger> , LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                // os << logger->getName();
                os << event->getLogger()->getName();
            }
        };

        class ThreadIdFormatItem : public LogFormatter::FormatterItem
        {
        public:
            ThreadIdFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getThreadId();
            }
        };

        class FiberIdFormatItem : public LogFormatter::FormatterItem
        {
        public:
            FiberIdFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getFiberId();
            }
        };

        class DateTimeFormatItem : public LogFormatter::FormatterItem
        {
        public:
            DateTimeFormatItem(const std::string &format = "%Y-%m-%d %H:%M:%S")
                : m_format(format)
            {
                if (m_format.empty())
                {
                    m_format = "%Y-%m-%d %H:%M:%S";
                }
            }
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                time_t t = (time_t)event->getTime();
                struct tm tm_time;
                localtime_r(&t, &tm_time);
                char buf[64];
                strftime(buf, sizeof(buf), m_format.c_str(), &tm_time);
                os << buf;
            }

        private:
            std::string m_format;
        };

        class FilenameFormatItem : public LogFormatter::FormatterItem
        {
        public:
            FilenameFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getFile();
            }
        };

        class LineFormatItem : public LogFormatter::FormatterItem
        {
        public:
            LineFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr event) override
            {
                os << event->getLine();
            }
        };

        class NewLineFormatItem : public LogFormatter::FormatterItem
        {
        public:
            NewLineFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr) override
            {
                os << std::endl;
            }
        };

        class TabFormatItem : public LogFormatter::FormatterItem
        {
        public:
            TabFormatItem(const std::string & = "") {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr) override
            {
                os << "\t";
            }
        };

        class StringFormatItem : public LogFormatter::FormatterItem
        {
        public:
            StringFormatItem(const std::string &str) : m_string(str) {}
            void format(std::shared_ptr<Logger>, LogLevel::Level, std::ostream &os, LogEvent::ptr) override
            {
                os << m_string;
            }

        private:
            std::string m_string;
        };
    } // end anonymous namespace

    void LogFormatter::init()
    {
        // str, format, type
        /*
        std::tuple 中的三个元素分别代表：
        std::string (主字符串): 如果是格式化指令，这里存指令字符（如 "d", "m"）；如果是普通字符串，这里存字符串本身。
        std::string (子格式): 只对带 {} 的格式化指令有效，存储 {} 内部的内容（如 "H:M"）。
        int (类型): 0 代表普通字符串，1 代表格式化指令。
        */
        std::vector<std::tuple<std::string, std::string, int>> vec;
        std::string nstr;

        // 核心循环 (for 循环遍历 m_pattern)
        for (size_t i = 0; i < m_pattern.size(); ++i)
        {
            if (m_pattern[i] != '%')  //遇到普通字符：如果当前字符不是 %，就把它追加到一个临时字符串 nstr 中。
            {
                nstr.append(1, m_pattern[i]); 
                continue; 
            }
            if ((i + 1) < m_pattern.size() && m_pattern[i + 1] == '%')  //遇到 %%：这是一个转义，表示想输出一个真正的 %。把它追加到 nstr 中，并跳过下一个 %。
            {
                nstr.append(1, '%');
                i++;
                continue;
            }

            size_t n = i + 1;
            int fmt_status = 0;  //fmt_status: 这是状态机的核心，它有三种状态  0:初始状态   1:读到了{，正在解析子格式  2:读到了}，子格式解析完成
            std::string str;  //用来存储格式化指令的字符（比如 "d", "p", "m"）。
            std::string fmt;  //用来存储子格式字符串（比如 "Y-m-d"）
            size_t fmt_begin = 0;

            while (n < m_pattern.size())
            {
                char ch = m_pattern[n];
                if (fmt_status == 0)
                {
                    // 在未进入大括号时，只接受字母或大括号开始/结束
                    if (!(isalpha((unsigned char)ch) || ch == '{' || ch == '}'))
                    {
                        break;
                    }
                    if (ch == '{')
                    {
                        str = m_pattern.substr(i + 1, n - i - 1);
                        fmt_status = 1;
                        n++;
                        fmt_begin = n;
                        continue;
                    }
                }
                else if (fmt_status == 1)
                {
                    // 进入大括号后，接受任意字符直到遇到匹配的 '}'
                    if (ch == '}')
                    {
                        fmt = m_pattern.substr(fmt_begin, n - fmt_begin);
                        fmt_status = 2;
                        break;
                    }
                    // 继续读取大括号内的任意字符
                    n++;
                    continue;
                }
                n++;
            }

            if (fmt_status == 0)
            {
                if (!nstr.empty())
                {
                    vec.push_back(std::make_tuple(nstr, "", 0));
                    nstr.clear();
                }
                str = m_pattern.substr(i + 1, n - i - 1);
                vec.push_back(std::make_tuple(str, fmt, 1));
                i = n > 0 ? n - 1 : 0;
            }
            else if (fmt_status == 1)
            {
                std::cout << "<<Error: pattern parse failed: " << m_pattern << " - " << m_pattern.substr(i) << ">>" << std::endl;
                vec.push_back(std::make_tuple("Error: pattern parse failed", fmt, 0));
                m_error = true;
            }
            else if (fmt_status == 2)
            {
                if (!nstr.empty())
                {
                    vec.push_back(std::make_tuple(nstr, "", 0));
                    nstr.clear();
                }
                vec.push_back(std::make_tuple(str, fmt, 1));
                // 已经读取到 '}'，将 i 设为 n，这样 for 循环的 ++i 会跳过 '}'
                i = n;
            }
        }

        if (!nstr.empty())
        {
            vec.push_back(std::make_tuple(nstr, "", 0));
        }

        // 使用静态工厂 map 创建 FormatItem 对象   这是一个静态 map，在程序第一次调用 init 时被初始化，并且只初始化一次
        static std::map<std::string, std::function<LogFormatter::FormatterItem::ptr(const std::string &str)>> s_format_items = {
#define XX(str, C)                                                                                \
    {                                                                                             \
        #str, [](const std::string &fmt) { return LogFormatter::FormatterItem::ptr(new C(fmt)); } \
    }
            XX(m, MessageFormatItem),
            XX(p, LevelFormatItem),
            XX(r, ElapseFormatItem),
            XX(c, NameFormatItem),
            XX(t, ThreadIdFormatItem),
            XX(n, NewLineFormatItem),
            XX(d, DateTimeFormatItem),
            XX(f, FilenameFormatItem),
            XX(l, LineFormatItem),
            XX(T, TabFormatItem),
            XX(F, FiberIdFormatItem),
#undef XX
        };

        /*
        举例：对于 "%d{%H:%M} %m%n"，经过第一阶段，vec 中的内容会是：
        [
            { "d", "H:M", 1 },       // %d{%H:%M}
            { " ", "", 0 },           // 空格
            { "m", "", 1 },            // %m
            { "n", "", 1 }             // %n
        ]
        其中每个元素是一个三元组 (str, format, type)，type 为 0 表示普通字符串，1 表示格式化指令
        之后，init 函数会遍历 vec，根据 type 决定创建哪种 FormatterItem 对象，并将其存入 m_items。
        这样，LogFormatter 就拥有了一系列具体的 FormatterItem 对象，能够根据日志事件动态生成格式化后的日志字符串。
        这就是典型的“策略模式”应用：不同的 FormatterItem 类实现了相同的接口（FormatterItem），但有不同的行为（format 方法），LogFormatter 通过组合这些策略对象，实现了灵活的日志格式化功能。
        */ 

        for (auto &item : vec)
        {
            // 检查类型：取出元组中的类型 int
            if (std::get<2>(item) == 0) // 如果是普通字符串 (类型 0)
            {
                // 直接创建一个 StringFormatItem 对象，并将字符串本身作为构造参数传进去
                m_items.push_back(FormatterItem::ptr(new StringFormatItem(std::get<0>(item))));
            }
            else // 如果是格式化指令 (类型 1)
            {
                auto it = s_format_items.find(std::get<0>(item)); // 从元组中取出指令字符串（如 "d"）,用这个字符串作为键，去 s_format_items 工厂 map 中查找对应的lambda函数
                if (it == s_format_items.end())
                {
                    // 比如模板里写了个非法的 %z）：为了程序的健壮性，它会创建一个特殊的 StringFormatItem 来显示错误信息。
                    m_items.push_back(FormatterItem::ptr(new StringFormatItem("<<error format %" + std::get<0>(item) + ">>")));
                    m_error = true;
                }
                else
                {
                    // 取出对应的 lambda 函数，并将元组中的子格式字符串（如 "H:M"）作为参数调用这个 lambda。lambda 函数会返回一个新创建的 DateTimeFormatItem 对象的智能指针。
                    m_items.push_back(it->second(std::get<1>(item)));
                }
            }
        }
    }

    LogManager::LogManager()
    {
        m_root.reset(new Logger);
        m_root->addAppender(LogAppender::ptr(new StdoutLogAppender));

        m_loggers[m_root->getName()] = m_root;

    }




    Logger::ptr LogManager::getLogger(const std::string &name)
    {
        auto it = m_loggers.find(name);
        if(it != m_loggers.end())
        {
            return it->second;
        }
        // return m_root;
        Logger::ptr logger(new Logger(name));
        logger->m_root = m_root;
        m_loggers[name] = logger;
        return logger;
    }

    struct LogAppenderDefine{
        int type = 0; //1 File, 2 Stdout
        LogLevel::Level level = LogLevel::UNKNOW;
        std::string formatter;
        std::string file;

        bool operator==(const LogAppenderDefine& other) const {
            return type == other.type && level == other.level && formatter == other.formatter && file == other.file;
        }

    };
    struct LogDefine{
        std::string name;
        LogLevel::Level level = LogLevel::UNKNOW;
        std::string formatter;
        std::vector<LogAppenderDefine> appenders;

        bool operator==(const LogDefine& other) const {
            return name == other.name && level == other.level && formatter == other.formatter && appenders == other.appenders;
        }

        bool operator<(const LogDefine& other) const {
            return name < other.name;
        }
    };

    // 单个 LogDefine 到 string
    template<>
    class LexicalCast<sylar::LogDefine, std::string> {
    public:
        std::string operator()(const sylar::LogDefine& ld) {
            YAML::Node node;
            node["name"] = ld.name;
            node["level"] = sylar::LogLevel::toString(ld.level);
            if (!ld.formatter.empty()) {
                node["formatter"] = ld.formatter;
            }
            for (auto& a : ld.appenders) {
                YAML::Node na;
                if (a.type == 1) {
                    na["type"] = "FileLogAppender";
                    na["file"] = a.file;
                } else if (a.type == 2) {
                    na["type"] = "StdoutLogAppender";
                }
                if (!a.formatter.empty()) {
                    na["formatter"] = a.formatter;
                }
                node["appenders"].push_back(na);
            }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    // string 到单个 LogDefine
    template<>
    class LexicalCast<std::string, sylar::LogDefine> {
    public:
        sylar::LogDefine operator()(const std::string& v) {
            YAML::Node node = YAML::Load(v);
            sylar::LogDefine ld;
            ld.name = node["name"].as<std::string>();
            ld.level = sylar::LogLevel::FromString(
                node["level"].IsDefined() ? node["level"].as<std::string>() : "UNKNOW");
            if (node["formatter"].IsDefined()) {
                ld.formatter = node["formatter"].as<std::string>();
            }
            if (node["appenders"].IsDefined()) {
                for (size_t i = 0; i < node["appenders"].size(); ++i) {
                    auto a = node["appenders"][i];
                    std::string type = a["type"].as<std::string>();
                    sylar::LogAppenderDefine lad;
                    if (type == "FileLogAppender") {
                        lad.type = 1;
                        lad.file = a["file"].as<std::string>();
                    } else if (type == "StdoutLogAppender") {
                        lad.type = 2;
                    }
                    if (a["level"].IsDefined()) {
                        lad.level = sylar::LogLevel::FromString(a["level"].as<std::string>());
                    } else {
                        lad.level = ld.level;  // 继承上一级 Logger 的 level
                    }
                    if (a["formatter"].IsDefined()) {
                        lad.formatter = a["formatter"].as<std::string>();
                    }
                    ld.appenders.push_back(lad);
                }
            }
            return ld;
        }
    };


    // 模板偏特化LogDefine`
    template<>
    class LexicalCast<std::string, std::set<LogDefine>>{
    public: 
        std::set<LogDefine> operator()(const std::string& v){
            YAML::Node node = YAML::Load(v);
            std::set<LogDefine> vec;
            
            for(size_t i = 0; i < node.size(); ++i){
                auto n = node[i];
                if(!n["name"].IsDefined()){
                    std::cout << "log config error: name is required" << std::endl;
                    continue;
                }
                LogDefine ld;
                ld.name = n["name"].as<std::string>();
                ld.level = sylar::LogLevel::FromString(n["level"].IsDefined() ? n["level"].as<std::string>() : "UNKNOW");
                if(n["formatter"].IsDefined()){
                    ld.formatter = n["formatter"].as<std::string>();
                }
                if(n["appenders"].IsDefined()){
                    for(size_t j = 0; j < n["appenders"].size(); ++j){
                        auto a = n["appenders"][j];
                        if(!a["type"].IsDefined()){
                            std::cout << "log config error: appender type is required" << std::endl;
                            continue;
                        }
                        std::string type = a["type"].as<std::string>();
                        LogAppenderDefine lad;
                        if(type == "FileLogAppender"){
                            lad.type = 1;
                            if(!a["file"].IsDefined()){
                                std::cout << "log config error: appender file is required" << std::endl;
                                continue;
                            }
                            lad.file = a["file"].as<std::string>();
                        }else if(type == "StdoutLogAppender"){
                            lad.type = 2;
                        }else{
                            std::cout << "log config error: appender type is invalid" << std::endl;
                            continue;
                        }
                        if(a["level"].IsDefined()){
                            lad.level = sylar::LogLevel::FromString(a["level"].as<std::string>());
                        }else{
                            lad.level = ld.level;  // 继承上一级 Logger 的 level
                        }
                        if(a["formatter"].IsDefined()){
                            lad.formatter = a["formatter"].as<std::string>();
                        }
                        ld.appenders.push_back(lad);
                    }
                }
                vec.insert(ld);
            }
            return vec;
        }
    };

    template<>
    class LexicalCast<std::set<LogDefine>,std::string>{
    public: 
        std::string operator()(const std::set<LogDefine>& v){
            YAML::Node node;
            for(auto& i :v){
                YAML::Node n;
                n["name"] = i.name;
                n["level"] = sylar::LogLevel::toString(i.level);
                if(!i.formatter.empty()){
                    n["formatter"] = i.formatter;
                }
                for(auto& a : i.appenders){
                    YAML::Node na;
                    na["type"] = a.type;
                    if(a.type == 1){
                        na["type"] = "FileLogAppender";
                        na["file"] = a.file;
                    }else if(a.type == 2){
                        na["type"] = "StdoutLogAppender";
                    }
                    na["level"] = sylar::LogLevel::toString(a.level);

                    if(!a.formatter.empty()){
                        na["formatter"] = a.formatter;
                    }
                    n["appenders"].push_back(na);
                }
                node.push_back(n);
            }
            // for(auto& i :v){
            //     node.push_back(YAML::Load(LexicalCast<LogDefine, std::string>()(i)));
            // }
            std::stringstream ss;
            ss << node;
            return ss.str();
        }
    };

    sylar::ConfigVar<std::set<LogDefine>>::ptr g_log_defines = sylar::Config::Lookup("logs", std::set<LogDefine>(), "logs config");

    struct LogIniter{
        LogIniter(){
            g_log_defines->addListener(0xF1E231, [](const std::set<LogDefine>& old_value, const std::set<LogDefine>& new_value){
                SYLAR_LOG_INFO(SYLAR_ROOT_LOG()) << "log config changed";
                // 新增
                for(auto& i : new_value){
                    auto it = old_value.find(i);
                    sylar::Logger::ptr logger;
                    if(it == old_value.end()){
                        // 新增logger
                        // logger.reset(new sylar::Logger(i.name));
                        logger = SYLAR_LOG_NAME(i.name);
                        
                    }else{
                        if(!(i==*it)){
                            // 修改的logger
                            logger = SYLAR_LOG_NAME(i.name);
                        }
                    }
                    logger->setLevel(i.level);
                    if(!i.formatter.empty()){
                        logger->setFormatter(i.formatter);
                    }
                    logger->clearAppenders();
                    for(auto& a : i.appenders)
                    {
                        sylar::LogAppender::ptr appender;
                        if(a.type == 1){
                            appender.reset(new sylar::FileLogAppender(a.file));
                        }else if(a.type == 2){
                            appender.reset(new sylar::StdoutLogAppender());
                        }
                        appender->setLevel(a.level);
                        if(!a.formatter.empty()){
                            sylar::LogFormatter::ptr fmt(new sylar::LogFormatter(a.formatter));
                            if(!fmt->isError()){
                                appender->setFormatter(fmt);
                            }
                        }
                        logger->addAppender(appender);
                    }
                }
                // 删除
                for(auto& i : old_value){
                    auto it = new_value.find(i);
                    if(it == new_value.end()){
                        // 删除logger
                       auto logger = SYLAR_LOG_NAME(i.name);
                       logger->setLevel((LogLevel::Level)(100));
                       logger->clearAppenders();
                      
                    }
                }
            });
        }
    };

    static LogIniter __log_init;

    std::string LogManager::toYamlString() const
    {
        YAML::Node node;
        for(auto& i : m_loggers){
            node.push_back(YAML::Load(i.second->toYamlString()));
        }
        std::stringstream ss;
        ss << node;
        return ss.str();
    }

    void LogManager::init()
    {
    }

} // namespace sylar

