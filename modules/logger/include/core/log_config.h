#ifndef MODULES_LOGGER_INCLUDE_CORE_LOG_CONFIG_H
#define MODULES_LOGGER_INCLUDE_CORE_LOG_CONFIG_H

#include "log_level.h"
#include <string>
#include <cstddef>

namespace modules {
namespace logger {

/**
 * @brief 日志配置结构
 * 
 * 支持全局配置和类型配置
 * 类型配置可以覆盖全局配置
 */
struct LogConfig {
    // ========== 文件配置 ==========
    std::string log_dir;              // 日志目录，默认 "logs"
    std::string log_file_prefix;      // 文件前缀，默认根据LogType自动生成
    std::string log_file_suffix;      // 文件后缀，默认 ".log"
    
    // ========== 文件大小和数量 ==========
    size_t max_file_size_mb;          // 最大文件大小（MB），默认 10
    size_t max_file_count;            // 最大文件数量，默认 5
    
    // ========== 输出配置 ==========
    bool enable_console_output;        // 是否输出到控制台，默认 false
    bool enable_file_output;           // 是否输出到文件，默认 true
    
    // ========== 级别配置 ==========
    LogLevel min_level;               // 最低日志级别，默认 DEBUG
    LogLevel max_level;               // 最高日志级别，默认 CRITICAL
    
    // ========== 异步配置 ==========
    bool async_mode;                  // 是否异步写入，默认 true
    size_t async_queue_size;          // 异步队列大小，默认 8192
    
    // ========== 格式化配置 ==========
    std::string log_pattern;          // 日志格式模式，默认 "[%Y-%m-%d %H:%M:%S.%e] [%l] %v"
    bool enable_thread_id;            // 是否包含线程ID，默认 false
    bool enable_file_location;        // 是否包含文件位置，默认 false
    
    /**
     * @brief 默认构造函数
     */
    LogConfig() 
        : log_dir("logs")
        , log_file_prefix("")
        , log_file_suffix(".log")
        , max_file_size_mb(10)
        , max_file_count(5)
        , enable_console_output(false)
        , enable_file_output(true)
        , min_level(LogLevel::DEBUG)
        , max_level(LogLevel::CRITICAL)
        , async_mode(true)
        , async_queue_size(8192)
        , log_pattern("[%Y-%m-%d %H:%M:%S.%e] [%l] %v")
        , enable_thread_id(false)
        , enable_file_location(false)
    {}
    
    /**
     * @brief 合并配置（类型配置覆盖全局配置）
     * @param other 要合并的配置
     */
    void merge(const LogConfig& other);
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_CORE_LOG_CONFIG_H

