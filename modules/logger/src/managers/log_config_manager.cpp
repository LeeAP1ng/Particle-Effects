#include "managers/log_config_manager.h"
#include "core/log_type.h"

namespace modules {
namespace logger {

LogConfigManager& LogConfigManager::getInstance() {
    static LogConfigManager instance;
    return instance;
}

void LogConfigManager::setGlobalConfig(const LogConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_ = config;
}

const LogConfig& LogConfigManager::getGlobalConfig() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return global_config_;
}

void LogConfigManager::setTypeConfig(LogType type, const LogConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type] = config;
}

const LogConfig& LogConfigManager::getTypeConfig(LogType type) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = type_configs_.find(type);
    if (it != type_configs_.end()) {
        return it->second;
    }
    static LogConfig empty_config;
    return empty_config;
}

LogConfig LogConfigManager::getFinalConfig(LogType type) const {
    std::lock_guard<std::mutex> lock(mutex_);
    LogConfig final_config = global_config_;  // 从全局配置开始
    
    // 如果该类型有独立配置，则合并（类型配置覆盖全局配置）
    auto it = type_configs_.find(type);
    if (it != type_configs_.end()) {
        final_config.merge(it->second);
    }
    
    // 如果文件前缀为空，根据类型自动生成
    if (final_config.log_file_prefix.empty()) {
        final_config.log_file_prefix = getDefaultPrefix(type);
    }
    
    return final_config;
}

void LogConfigManager::setGlobalLogDir(const std::string& dir) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_.log_dir = dir;
}

void LogConfigManager::setGlobalMaxFileSizeMB(size_t size_mb) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_.max_file_size_mb = size_mb;
}

void LogConfigManager::setGlobalMaxFileCount(size_t count) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_.max_file_count = count;
}

void LogConfigManager::setGlobalMinLevel(LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_.min_level = level;
}

void LogConfigManager::setGlobalEnableConsole(bool enable) {
    std::lock_guard<std::mutex> lock(mutex_);
    global_config_.enable_console_output = enable;
}

void LogConfigManager::setTypeLogDir(LogType type, const std::string& dir) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type].log_dir = dir;
}

void LogConfigManager::setTypeMaxFileSizeMB(LogType type, size_t size_mb) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type].max_file_size_mb = size_mb;
}

void LogConfigManager::setTypeMaxFileCount(LogType type, size_t count) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type].max_file_count = count;
}

void LogConfigManager::setTypeMinLevel(LogType type, LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type].min_level = level;
}

void LogConfigManager::setTypeEnableConsole(LogType type, bool enable) {
    std::lock_guard<std::mutex> lock(mutex_);
    type_configs_[type].enable_console_output = enable;
}

void LogConfigManager::configureType(LogType type, 
                                    const std::string& dir,
                                    size_t max_size_mb,
                                    size_t max_count,
                                    LogLevel min_level,
                                    bool enable_console) {
    std::lock_guard<std::mutex> lock(mutex_);
    LogConfig& config = type_configs_[type];
    if (!dir.empty()) {
        config.log_dir = dir;
    }
    if (max_size_mb > 0) {
        config.max_file_size_mb = max_size_mb;
    }
    if (max_count > 0) {
        config.max_file_count = max_count;
    }
    config.min_level = min_level;
    config.enable_console_output = enable_console;
}

} // namespace logger
} // namespace modules

