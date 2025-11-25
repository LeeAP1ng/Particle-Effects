#ifndef MODULES_LOGGER_INCLUDE_MANAGERS_LOG_CONFIG_MANAGER_H
#define MODULES_LOGGER_INCLUDE_MANAGERS_LOG_CONFIG_MANAGER_H

#include "../core/log_config.h"
#include "../core/log_type.h"
#include "../core/log_level.h"
#include <string>
#include <map>
#include <mutex>

namespace modules {
namespace logger {

/**
 * @brief 日志配置管理器
 * 
 * 管理全局配置和类型配置
 * 支持配置合并（类型配置覆盖全局配置）
 */
class LogConfigManager {
public:
    /**
     * @brief 获取单例实例
     */
    static LogConfigManager& getInstance();
    
    // ========== 全局配置 ==========
    /**
     * @brief 设置全局配置
     */
    void setGlobalConfig(const LogConfig& config);
    
    /**
     * @brief 获取全局配置
     */
    const LogConfig& getGlobalConfig() const;
    
    // ========== 类型配置 ==========
    /**
     * @brief 设置类型配置
     */
    void setTypeConfig(LogType type, const LogConfig& config);
    
    /**
     * @brief 获取类型配置
     */
    const LogConfig& getTypeConfig(LogType type) const;
    
    /**
     * @brief 获取最终配置（类型配置 + 全局配置合并）
     */
    LogConfig getFinalConfig(LogType type) const;
    
    // ========== 便捷配置方法 ==========
    // 全局配置
    void setGlobalLogDir(const std::string& dir);
    void setGlobalMaxFileSizeMB(size_t size_mb);
    void setGlobalMaxFileCount(size_t count);
    void setGlobalMinLevel(LogLevel level);
    void setGlobalEnableConsole(bool enable);
    
    // 类型配置
    void setTypeLogDir(LogType type, const std::string& dir);
    void setTypeMaxFileSizeMB(LogType type, size_t size_mb);
    void setTypeMaxFileCount(LogType type, size_t count);
    void setTypeMinLevel(LogType type, LogLevel level);
    void setTypeEnableConsole(LogType type, bool enable);
    
    /**
     * @brief 批量配置类型
     */
    void configureType(LogType type, 
                      const std::string& dir = "",
                      size_t max_size_mb = 0,
                      size_t max_count = 0,
                      LogLevel min_level = LogLevel::DEBUG,
                      bool enable_console = false);

private:
    LogConfigManager() = default;
    LogConfigManager(const LogConfigManager&) = delete;
    LogConfigManager& operator=(const LogConfigManager&) = delete;
    
    mutable std::mutex mutex_;
    LogConfig global_config_;                                    // 全局配置
    std::map<LogType, LogConfig> type_configs_;                 // 类型配置
};

} // namespace logger
} // namespace modules

#endif // MODULES_LOGGER_INCLUDE_MANAGERS_LOG_CONFIG_MANAGER_H

