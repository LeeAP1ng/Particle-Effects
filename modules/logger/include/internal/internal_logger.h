#ifndef MODULES_LOGGER_INCLUDE_INTERNAL_INTERNAL_LOGGER_H
#define MODULES_LOGGER_INCLUDE_INTERNAL_INTERNAL_LOGGER_H

#include "../core/log_level.h"
#include "../core/system_log_config.h"
#include <memory>
#include <mutex>

namespace spdlog {
class logger;

namespace level {
enum level_enum : int;
}
} // namespace spdlog

namespace modules {
namespace logger {
namespace internal {

/**
 * @brief 系统日志记录器（内部使用）
 * 
 * 用于记录日志系统自身的运行状态
 * 使用底层实现，避免循环依赖
 * 用户不可见，不对外开放
 */
class InternalLogger {
public:
    /**
     * @brief 获取单例实例
     */
    static InternalLogger& getInstance();
    
    /**
     * @brief 初始化系统日志
     */
    void init(const SystemLogConfig& config = SystemLogConfig());
    
    /**
     * @brief 记录系统日志
     */
    void log(LogLevel level, const std::string& message);
    
    /**
     * @brief 设置是否启用
     */
    void setEnabled(bool enabled) { enabled_ = enabled; }
    
    /**
     * @brief 刷新缓冲区
     */
    void flush();

private:
    InternalLogger() = default;
    ~InternalLogger();
    InternalLogger(const InternalLogger&) = delete;
    InternalLogger& operator=(const InternalLogger&) = delete;
    
    bool enabled_;
    bool is_logging_;  // 防止递归
    std::shared_ptr<spdlog::logger> direct_logger_;  // 直接使用spdlog，不经过LogManager
    std::mutex mutex_;
    
    /**
     * @brief 创建系统日志logger
     */
    void createLogger(const SystemLogConfig& config);
    
    /**
     * @brief 转换日志级别
     */
    spdlog::level::level_enum toSpdlogLevel(LogLevel level) const;
    
    /**
     * @brief 确保日志目录存在
     */
    void ensureLogDirExists(const std::string& log_dir) const;
};

// 系统日志宏（内部使用）
#define INTERNAL_LOG(level, msg) \
    ::modules::logger::internal::InternalLogger::getInstance().log(level, msg)

#define INTERNAL_LOG_DEBUG(msg) \
    INTERNAL_LOG(modules::logger::LogLevel::DEBUG, msg)

#define INTERNAL_LOG_INFO(msg) \
    INTERNAL_LOG(modules::logger::LogLevel::INFO, msg)

#define INTERNAL_LOG_WARNING(msg) \
    INTERNAL_LOG(modules::logger::LogLevel::WARNING, msg)

#define INTERNAL_LOG_ERROR(msg) \
    INTERNAL_LOG(modules::logger::LogLevel::ERROR, msg)

#define INTERNAL_LOG_CRITICAL(msg) \
    INTERNAL_LOG(modules::logger::LogLevel::CRITICAL, msg)

} // namespace internal
} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_INTERNAL_INTERNAL_LOGGER_H

