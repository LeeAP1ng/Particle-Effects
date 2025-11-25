#include "internal/internal_logger.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <vector>
#include <sys/stat.h>
#include <sys/types.h>
#include <iostream>

namespace modules {
namespace logger {
namespace internal {

InternalLogger& InternalLogger::getInstance() {
    static InternalLogger instance;
    return instance;
}

InternalLogger::~InternalLogger() {
    if (direct_logger_) {
        direct_logger_->flush();
    }
}

void InternalLogger::init(const SystemLogConfig& config) {
    std::lock_guard<std::mutex> lock(mutex_);
    enabled_ = config.enabled;
    is_logging_ = false;
    createLogger(config);
}

void InternalLogger::log(LogLevel level, const std::string& message) {
    if (!enabled_ || is_logging_) {
        return;  // 防止递归
    }
    
    std::lock_guard<std::mutex> lock(mutex_);
    is_logging_ = true;
    
    try {
        if (direct_logger_) {
            spdlog::level::level_enum spd_level = toSpdlogLevel(level);
            direct_logger_->log(spd_level, message);
        } else {
            // 如果连系统日志都失败了，只能输出到stderr
            std::cerr << "[SYSTEM_LOG_ERROR] " << message << std::endl;
        }
    } catch (...) {
        // 如果连系统日志都失败了，只能输出到stderr
        std::cerr << "[SYSTEM_LOG_ERROR] " << message << std::endl;
    }
    
    is_logging_ = false;
}

void InternalLogger::flush() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (direct_logger_) {
        direct_logger_->flush();
    }
}

void InternalLogger::createLogger(const SystemLogConfig& config) {
    std::vector<spdlog::sink_ptr> sinks;
    
    // 文件sink
    std::string log_path = config.log_dir + "/" + config.log_file_prefix + config.log_file_suffix;
    ensureLogDirExists(config.log_dir);
    size_t max_size = config.max_file_size_mb * 1024 * 1024;
    auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
        log_path, max_size, config.max_file_count
    );
    sinks.push_back(file_sink);
    
    // 控制台sink（如果启用）
    if (config.enable_console_output) {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        sinks.push_back(console_sink);
    }
    
    // 创建logger（直接使用spdlog，不经过LogManager）
    direct_logger_ = std::make_shared<spdlog::logger>(
        config.log_file_prefix, sinks.begin(), sinks.end()
    );
    
    // 设置级别
    spdlog::level::level_enum min_level = toSpdlogLevel(config.min_level);
    direct_logger_->set_level(min_level);
    direct_logger_->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [SYSTEM] [%l] %v");
    
    spdlog::register_logger(direct_logger_);
}

spdlog::level::level_enum InternalLogger::toSpdlogLevel(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:    return spdlog::level::debug;
        case LogLevel::INFO:     return spdlog::level::info;
        case LogLevel::WARNING:  return spdlog::level::warn;
        case LogLevel::ERROR:    return spdlog::level::err;
        case LogLevel::CRITICAL: return spdlog::level::critical;
        default:                 return spdlog::level::info;
    }
}

void InternalLogger::ensureLogDirExists(const std::string& log_dir) const {
    struct stat info;
    if (stat(log_dir.c_str(), &info) != 0) {
        // 目录不存在，递归创建
        std::string path = log_dir;
        size_t pos = 0;
        while ((pos = path.find('/', pos + 1)) != std::string::npos) {
            std::string subdir = path.substr(0, pos);
            if (stat(subdir.c_str(), &info) != 0) {
                mkdir(subdir.c_str(), 0755);
            }
        }
        if (stat(path.c_str(), &info) != 0) {
            mkdir(path.c_str(), 0755);
        }
    }
}

} // namespace internal
} // namespace logger
} // namespace modules

