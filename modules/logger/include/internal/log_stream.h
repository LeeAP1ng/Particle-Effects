#ifndef MODULES_LOGGER_INCLUDE_INTERNAL_LOG_STREAM_H
#define MODULES_LOGGER_INCLUDE_INTERNAL_LOG_STREAM_H

#include "../core/logger.h"
#include "../core/log_type.h"
#include "../core/log_level.h"
#include <sstream>
#include <memory>

namespace modules {
namespace logger {

/**
 * @brief 日志流对象
 * 
 * 用于实现流式日志接口，如：LOG_INFO("user") << "message" << value;
 * 在析构时自动调用logger记录日志，并确保关键日志立即落盘
 */
class LogStream {
public:
    /**
     * @brief 构造函数
     * @param level 日志级别
     * @param logger 日志器实例
     */
    LogStream(LogLevel level, std::shared_ptr<ILogger> logger)
        : level_(level), logger_(logger) {}
    
    /**
     * @brief 析构函数（自动记录日志并确保关键日志落盘）
     * 
     * 对于ERROR和CRITICAL级别的日志，自动flush确保立即落盘
     * 这是可靠性保证的关键机制，即使程序崩溃也能保证关键日志不丢失
     */
    ~LogStream() {
        if (logger_ && !stream_.str().empty()) {
            logger_->log(level_, stream_.str());
            
            // 关键日志级别自动flush，确保不丢失
            // ERROR和CRITICAL级别的日志必须立即落盘
            // 即使程序崩溃，这些日志也已经写入磁盘
            if (level_ == LogLevel::ERROR || level_ == LogLevel::CRITICAL) {
                logger_->flush();
            }
        }
    }
    
    // 禁止拷贝和移动
    LogStream(const LogStream&) = delete;
    LogStream& operator=(const LogStream&) = delete;
    LogStream(LogStream&&) = delete;
    LogStream& operator=(LogStream&&) = delete;
    
    /**
     * @brief 流式输出操作符
     */
    template<typename T>
    LogStream& operator<<(const T& value) {
        stream_ << value;
        return *this;
    }
    
    /**
     * @brief 支持std::endl等操作符
     */
    LogStream& operator<<(std::ostream& (*manip)(std::ostream&)) {
        stream_ << manip;
        return *this;
    }

private:
    LogLevel level_;
    std::shared_ptr<ILogger> logger_;
    std::ostringstream stream_;
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_INTERNAL_LOG_STREAM_H

