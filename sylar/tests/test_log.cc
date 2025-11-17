#include <iostream>
#include "../src/log.h"
#include "../src/util.h"

int main(){
    sylar::Logger::ptr logger(new sylar::Logger);
    logger->addAppender(sylar::LogAppender::ptr(new sylar::StdoutLogAppender));

    // sylar::LogEvent::ptr event(new sylar::LogEvent(logger, sylar::LogLevel::DEBUG, __FILE__,__LINE__,0, sylar::getThreadId(), sylar::getFiberId(), time(0)));
    // event->getSS() << "hello sylar log";
    // logger->log(sylar::LogLevel::DEBUG,event);

    // SYLAR_LOG_INFO(logger) << "test macro";
    // SYLAR_LOG_ERROR(logger) << "test macro error";

    sylar::FileLogAppender::ptr file_appender(new sylar::FileLogAppender("./log.txt"));
    logger->addAppender(file_appender);

    sylar::LogFormatter::ptr fmt(new sylar::LogFormatter("%d%T%p%T%m%n"));
    file_appender->setFormatter(fmt);

    file_appender->setLevel(sylar::LogLevel::ERROR);

    SYLAR_LOG_INFO(logger) << "test file appender";
    SYLAR_LOG_ERROR(logger) << "test file appender error";

    SYLAR_LOG_FMT_INFO(logger, "test macro fmt %s", "aa");
    SYLAR_LOG_FMT_ERROR(logger, "test macro fmt %s", "bb");

    auto l = sylar::LoggerMgr::getInstance()->getLogger("xx");
    SYLAR_LOG_INFO(l) << "logmanager test";

    return 0;
}