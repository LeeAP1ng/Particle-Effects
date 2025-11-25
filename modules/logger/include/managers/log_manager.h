#ifndef MODULES_LOGGER_INCLUDE_MANAGERS_LOG_MANAGER_H
#define MODULES_LOGGER_INCLUDE_MANAGERS_LOG_MANAGER_H

#include "../core/logger.h"
#include "../core/log_type.h"
#include "../core/log_level.h"
#include "../core/log_config.h"
#include <memory>
#include <map>
#include <mutex>

namespace modules {
namespace logger {

/**
 * @brief 日志管理器
 * 
 * 统一管理所有类型的日志器
 * 支持按类型获取日志器
 */
class LogManager {
public:
    /**
     * @brief 初始化日志系统
     */
    static void init();
    
    /**
     * @brief 使用全局配置初始化
     */
    static void init(const LogConfig& global_config);
    
    /**
     * @brief 获取指定类型的日志器（按枚举）
     */
    static std::shared_ptr<ILogger> getLogger(LogType type);
    
    /**
     * @brief 获取指定前缀的日志器（按字符串前缀）
     * @param prefix 日志前缀，如 "user", "exception", "custom_module" 等
     */
    static std::shared_ptr<ILogger> getLogger(const std::string& prefix);
    
    /**
     * @brief 设置类型级别阈值
     */
    static void setTypeMinLevel(LogType type, LogLevel level);
    
    /**
     * @brief 记录日志（供宏使用，按枚举类型）
     */
    static void log(LogType type, LogLevel level, const std::string& message);
    
    /**
     * @brief 记录日志（供宏使用，按字符串前缀）
     */
    static void log(const std::string& prefix, LogLevel level, const std::string& message);
    
    /**
     * @brief 刷新所有日志
     */
    static void flushAll();
    
    /**
     * @brief 检查是否已初始化
     */
    static bool isInitialized();

private:
    LogManager() = default;
    
    static std::mutex mutex_;
    static bool initialized_;
    static std::map<LogType, std::shared_ptr<ILogger>> loggers_;  // 按枚举类型
    static std::map<std::string, std::shared_ptr<ILogger>> prefix_loggers_;  // 按字符串前缀
    
    /**
     * @brief 创建日志器（按枚举类型）
     */
    static std::shared_ptr<ILogger> createLogger(LogType type);
    
    /**
     * @brief 创建日志器（按字符串前缀）
     */
    static std::shared_ptr<ILogger> createLogger(const std::string& prefix);
    
    /**
     * @brief 注册程序退出时的处理函数
     * 
     * 注册atexit和信号处理函数，确保程序退出时（包括异常退出）
     * 所有日志都能正确落盘
     */
    static void registerExitHandlers();
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_MANAGERS_LOG_MANAGER_H

