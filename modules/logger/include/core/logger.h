#ifndef MODULES_LOGGER_INCLUDE_CORE_LOGGER_H
#define MODULES_LOGGER_INCLUDE_CORE_LOGGER_H

#include "log_level.h"
#include <string>

namespace modules {
namespace logger {

/**
 * @brief 日志器抽象接口
 * 
 * 所有日志实现的基类
 * 支持策略模式，可以切换不同的实现（spdlog、glog等）
 */
class ILogger {
public:
    virtual ~ILogger() = default;
    
    /**
     * @brief 记录日志
     * @param level 日志级别
     * @param message 日志消息
     */
    virtual void log(LogLevel level, const std::string& message) = 0;
    
    /**
     * @brief 刷新缓冲区
     * 
     * 确保所有待写入的日志都写入到磁盘
     */
    virtual void flush() = 0;
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_CORE_LOGGER_H

