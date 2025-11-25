#ifndef MODULES_LOGGER_INCLUDE_CORE_SYSTEM_LOG_CONFIG_H
#define MODULES_LOGGER_INCLUDE_CORE_SYSTEM_LOG_CONFIG_H

#include "log_level.h"
#include <string>
#include <cstddef>

namespace modules {
namespace logger {

/**
 * @brief 系统日志配置结构
 * 
 * 用于日志系统自身的日志记录
 * 用户不可见，系统内部使用
 */
struct SystemLogConfig {
    std::string log_dir;              // 系统日志目录，默认 "logs/system"
    std::string log_file_prefix;      // 文件前缀，默认 "logger_system"
    std::string log_file_suffix;      // 文件后缀，默认 ".log"
    size_t max_file_size_mb;          // 最大文件大小，默认 5MB（系统日志通常较小）
    size_t max_file_count;            // 最大文件数量，默认 3
    bool enable_console_output;        // 是否输出到控制台，默认 true（重要错误需要看到）
    LogLevel min_level;               // 最低级别，默认 WARNING（只记录警告及以上）
    bool async_mode;                  // 是否异步，默认 false（系统日志需要立即写入）
    bool enabled;                     // 是否启用系统日志，默认 true
    
    /**
     * @brief 默认构造函数
     */
    SystemLogConfig()
        : log_dir("logs/system")
        , log_file_prefix("logger_system")
        , log_file_suffix(".log")
        , max_file_size_mb(5)
        , max_file_count(3)
        , enable_console_output(true)
        , min_level(LogLevel::WARNING)
        , async_mode(false)
        , enabled(true)
    {}
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_CORE_SYSTEM_LOG_CONFIG_H

