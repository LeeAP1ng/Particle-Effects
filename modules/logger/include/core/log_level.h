#ifndef MODULES_LOGGER_INCLUDE_CORE_LOG_LEVEL_H
#define MODULES_LOGGER_INCLUDE_CORE_LOG_LEVEL_H

namespace modules {
namespace logger {

/**
 * @brief 日志级别枚举
 */
enum class LogLevel {
    DEBUG = 0,      // 调试信息
    INFO = 1,       // 一般信息
    WARNING = 2,    // 警告
    ERROR = 3,      // 错误
    CRITICAL = 4    // 严重错误
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_CORE_LOG_LEVEL_H

