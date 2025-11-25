#ifndef MODULES_LOGGER_INCLUDE_IMPLEMENTATIONS_SPDLOG_LOGGER_H
#define MODULES_LOGGER_INCLUDE_IMPLEMENTATIONS_SPDLOG_LOGGER_H

#include "../core/logger.h"
#include "../core/log_config.h"
#include <memory>
#include <spdlog/spdlog.h>
#include <spdlog/async.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

namespace modules {
namespace logger {

/**
 * @brief spdlog日志器实现
 * 
 * 封装spdlog，实现ILogger接口
 * 支持同步和异步两种模式
 */
class SpdlogLogger : public ILogger {
public:
    /**
     * @brief 构造函数
     * @param config 日志配置
     */
    explicit SpdlogLogger(const LogConfig& config);
    
    /**
     * @brief 析构函数
     */
    ~SpdlogLogger() override;
    
    /**
     * @brief 记录日志
     */
    void log(LogLevel level, const std::string& message) override;
    
    /**
     * @brief 刷新缓冲区
     */
    void flush() override;
    
    /**
     * @brief 获取底层spdlog logger
     */
    std::shared_ptr<spdlog::logger> getSpdlogLogger() const { return m_spdlog_logger_; }

private:
    LogConfig m_config_;
    std::shared_ptr<spdlog::logger> m_spdlog_logger_;
    
    /**
     * @brief 创建同步logger
     */
    void createSyncLogger(const LogConfig& config);
    
    /**
     * @brief 创建异步logger
     */
    void createAsyncLogger(const LogConfig& config);
    
    /**
     * @brief 转换日志级别
     */
    spdlog::level::level_enum toSpdlogLevel(LogLevel level) const;
    
    /**
     * @brief 确保日志目录存在
     */
    void ensureLogDirExists(const std::string& log_dir) const;
    
    /**
     * @brief 初始化异步线程池（全局一次）
     */
    static void initAsyncThreadPool();
    
    static bool m_async_thread_pool_initialized_;
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_IMPLEMENTATIONS_SPDLOG_LOGGER_H

