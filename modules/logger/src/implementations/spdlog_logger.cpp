#include "implementations/spdlog_logger.h"
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <vector>
#include <sys/stat.h>
#include <sys/types.h>
#include <string>

namespace modules {
namespace logger {

// 静态成员初始化
bool SpdlogLogger::m_async_thread_pool_initialized_ = false;

SpdlogLogger::SpdlogLogger(const LogConfig& config)
    : m_config_(config)
{
    ensureLogDirExists(m_config_.log_dir);
    
    // 根据配置选择同步或异步模式
    if (m_config_.async_mode) {
        createAsyncLogger(config);
    } else {
        createSyncLogger(config);
    }
}

SpdlogLogger::~SpdlogLogger() {
    if (m_spdlog_logger_) {
        m_spdlog_logger_->flush();
    }
}

void SpdlogLogger::log(LogLevel level, const std::string& message) {
    if (!m_spdlog_logger_) {
        return;
    }
    
    spdlog::level::level_enum spd_level = toSpdlogLevel(level);
    m_spdlog_logger_->log(spd_level, message);
}

void SpdlogLogger::flush() {
    if (m_spdlog_logger_) {
        m_spdlog_logger_->flush();
    }
}

void SpdlogLogger::createSyncLogger(const LogConfig& config) {
    std::vector<spdlog::sink_ptr> sinks;
    
    // 文件sink（如果启用文件输出）
    if (config.enable_file_output) {
        std::string log_path = config.log_dir + "/" + config.log_file_prefix + config.log_file_suffix;
        size_t max_size = config.max_file_size_mb * 1024 * 1024;
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_path, max_size, config.max_file_count
        );
        sinks.push_back(file_sink);
    }
    
    // 控制台sink（如果启用控制台输出）
    if (config.enable_console_output) {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        sinks.push_back(console_sink);
    }
    
    if (sinks.empty()) {
        // 如果没有sink，创建一个null sink
        return;
    }
    
    // 创建logger
    m_spdlog_logger_ = std::make_shared<spdlog::logger>(
        config.log_file_prefix, sinks.begin(), sinks.end()
    );
    m_spdlog_logger_->set_level(spdlog::level::debug);
    m_spdlog_logger_->set_pattern(config.log_pattern);
    
    // 设置flush策略：ERROR和CRITICAL级别自动flush
    // 这确保关键日志立即落盘
    m_spdlog_logger_->flush_on(spdlog::level::err);
    m_spdlog_logger_->flush_on(spdlog::level::critical);
    
    spdlog::register_logger(m_spdlog_logger_);
}

void SpdlogLogger::createAsyncLogger(const LogConfig& config) {
    // 初始化异步线程池（全局一次）
    initAsyncThreadPool();
    
    std::vector<spdlog::sink_ptr> sinks;
    
    // 文件sink
    if (config.enable_file_output) {
        std::string log_path = config.log_dir + "/" + config.log_file_prefix + config.log_file_suffix;
        size_t max_size = config.max_file_size_mb * 1024 * 1024;
        auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
            log_path, max_size, config.max_file_count
        );
        sinks.push_back(file_sink);
    }
    
    // 控制台sink
    if (config.enable_console_output) {
        auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
        sinks.push_back(console_sink);
    }
    
    if (sinks.empty()) {
        return;
    }
    
    // 创建异步logger
    // 使用block策略：当队列满时阻塞，确保不丢失日志
    // 这是可靠性保证的关键配置
    m_spdlog_logger_ = std::make_shared<spdlog::async_logger>(
        config.log_file_prefix,
        sinks.begin(),
        sinks.end(),
        spdlog::thread_pool(),
        spdlog::async_overflow_policy::block  // 阻塞策略，确保不丢失
    );
    
    m_spdlog_logger_->set_level(spdlog::level::debug);
    m_spdlog_logger_->set_pattern(config.log_pattern);
    
    // 设置flush策略：ERROR和CRITICAL级别自动flush
    // 这确保关键日志立即落盘
    m_spdlog_logger_->flush_on(spdlog::level::err);
    m_spdlog_logger_->flush_on(spdlog::level::critical);
    
    spdlog::register_logger(m_spdlog_logger_);
}

void SpdlogLogger::initAsyncThreadPool() {
    if (!m_async_thread_pool_initialized_) {
        spdlog::init_thread_pool(8192, 1);
        m_async_thread_pool_initialized_ = true;
    }
}

spdlog::level::level_enum SpdlogLogger::toSpdlogLevel(LogLevel level) const {
    switch (level) {
        case LogLevel::DEBUG:    return spdlog::level::debug;
        case LogLevel::INFO:     return spdlog::level::info;
        case LogLevel::WARNING:  return spdlog::level::warn;
        case LogLevel::ERROR:    return spdlog::level::err;
        case LogLevel::CRITICAL: return spdlog::level::critical;
        default:                 return spdlog::level::info;
    }
}

void SpdlogLogger::ensureLogDirExists(const std::string& log_dir) const {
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

} // namespace logger
} // namespace modules

