#ifndef MODULES_LOGGER_INCLUDE_CORE_LOG_TYPE_H
#define MODULES_LOGGER_INCLUDE_CORE_LOG_TYPE_H

namespace modules {
namespace logger {

/**
 * @brief 日志类型枚举
 */
enum class LogType {
    USER,        // 用户日志
    EXCEPTION,   // 异常日志
    SYSTEM,      // 系统日志
    PERFORMANCE, // 性能日志
    AUDIT,       // 审计日志
    DEBUG        // 调试日志
};

/**
 * @brief 获取日志类型的默认文件前缀
 */
inline const char* getDefaultPrefix(LogType type) {
    switch (type) {
        case LogType::USER: return "user";
        case LogType::EXCEPTION: return "exception";
        case LogType::SYSTEM: return "system";
        case LogType::PERFORMANCE: return "performance";
        case LogType::AUDIT: return "audit";
        case LogType::DEBUG: return "debug";
        default: return "app";
    }
}

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_CORE_LOG_TYPE_H

