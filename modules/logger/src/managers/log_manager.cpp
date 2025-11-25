#include "managers/log_manager.h"
#include "managers/log_config_manager.h"
#include "implementations/spdlog_logger.h"
#include "internal/internal_logger.h"
#include <cstdlib>
#include <csignal>

namespace modules {
namespace logger {

// 静态成员定义
std::mutex LogManager::mutex_;
bool LogManager::initialized_ = false;
std::map<LogType, std::shared_ptr<ILogger>> LogManager::loggers_;
std::map<std::string, std::shared_ptr<ILogger>> LogManager::prefix_loggers_;

// 全局析构器，程序退出时自动flush
class LogManagerAutoFlusher {
public:
    ~LogManagerAutoFlusher() {
        // 程序退出时确保所有日志落盘
        LogManager::flushAll();
    }
};

// 静态全局对象，程序退出时自动析构并flush
static LogManagerAutoFlusher g_auto_flusher;

// 信号处理函数，处理异常退出
static void signalHandler(int signal) {
    // 异常退出时立即flush所有日志
    LogManager::flushAll();
    // 恢复默认信号处理并重新发送信号
    std::signal(signal, SIG_DFL);
    std::raise(signal);
}

void LogManager::init() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (initialized_) {
        return;
    }
    
    try {
        // 初始化系统日志
        internal::InternalLogger::getInstance().init();
        INTERNAL_LOG_INFO("LogManager initializing...");
        
        // 初始化所有类型的日志器
        for (int i = 0; i <= static_cast<int>(LogType::DEBUG); ++i) {
            LogType type = static_cast<LogType>(i);
            loggers_[type] = createLogger(type);
        }
        
        initialized_ = true;
        
        // 注册程序退出时的自动flush（双重保障）
        registerExitHandlers();
        
        INTERNAL_LOG_INFO("LogManager initialized successfully");
    } catch (const std::exception& e) {
        INTERNAL_LOG_ERROR(std::string("LogManager initialization failed: ") + e.what());
        throw;
    }
}

void LogManager::init(const LogConfig& global_config) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // 设置全局配置
    LogConfigManager::getInstance().setGlobalConfig(global_config);
    
    // 初始化
    init();
}

std::shared_ptr<ILogger> LogManager::getLogger(LogType type) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // 如果未初始化，自动初始化
    if (!initialized_) {
        init();
    }
    
    auto it = loggers_.find(type);
    if (it != loggers_.end()) {
        return it->second;
    }
    
    // 如果不存在，创建新的
    auto logger = createLogger(type);
    loggers_[type] = logger;
    return logger;
}

std::shared_ptr<ILogger> LogManager::getLogger(const std::string& prefix) {
    std::lock_guard<std::mutex> lock(mutex_);
    
    // 如果未初始化，自动初始化
    if (!initialized_) {
        init();
    }
    
    // 先查找是否已存在
    auto it = prefix_loggers_.find(prefix);
    if (it != prefix_loggers_.end()) {
        return it->second;
    }
    
    // 如果不存在，创建新的
    auto logger = createLogger(prefix);
    prefix_loggers_[prefix] = logger;
    return logger;
}

void LogManager::setTypeMinLevel(LogType type, LogLevel level) {
    std::lock_guard<std::mutex> lock(mutex_);
    LogConfigManager::getInstance().setTypeMinLevel(type, level);
    
    // 重新创建日志器以应用新配置
    loggers_[type] = createLogger(type);
}

void LogManager::log(LogType type, LogLevel level, const std::string& message) {
    auto logger = getLogger(type);
    if (logger) {
        // 检查级别阈值
        LogConfig config = LogConfigManager::getInstance().getFinalConfig(type);
        if (level >= config.min_level && level <= config.max_level) {
            logger->log(level, message);
        }
    }
}

void LogManager::log(const std::string& prefix, LogLevel level, const std::string& message) {
    auto logger = getLogger(prefix);
    if (logger) {
        // 获取全局配置
        LogConfig config = LogConfigManager::getInstance().getGlobalConfig();
        
        // 检查级别阈值
        if (level >= config.min_level && level <= config.max_level) {
            logger->log(level, message);
        }
    }
}

void LogManager::flushAll() {
    std::lock_guard<std::mutex> lock(mutex_);
    for (auto& pair : loggers_) {
        if (pair.second) {
            pair.second->flush();
        }
    }
    for (auto& pair : prefix_loggers_) {
        if (pair.second) {
            pair.second->flush();
        }
    }
}

bool LogManager::isInitialized() {
    std::lock_guard<std::mutex> lock(mutex_);
    return initialized_;
}

std::shared_ptr<ILogger> LogManager::createLogger(LogType type) {
    try {
        // 获取最终配置（类型配置 + 全局配置）
        LogConfig config = LogConfigManager::getInstance().getFinalConfig(type);
        
        // 创建spdlog实现
        return std::make_shared<SpdlogLogger>(config);
    } catch (const std::exception& e) {
        INTERNAL_LOG_ERROR(
            std::string("Failed to create logger for type: ") + 
            std::to_string(static_cast<int>(type)) + 
            ", error: " + e.what()
        );
        return nullptr;
    }
}

std::shared_ptr<ILogger> LogManager::createLogger(const std::string& prefix) {
    try {
        // 获取全局配置
        LogConfig config = LogConfigManager::getInstance().getGlobalConfig();
        
        // 设置文件前缀
        config.log_file_prefix = prefix;
        
        // 创建spdlog实现
        return std::make_shared<SpdlogLogger>(config);
    } catch (const std::exception& e) {
        INTERNAL_LOG_ERROR(
            std::string("Failed to create logger for prefix: ") + prefix + 
            ", error: " + e.what()
        );
        return nullptr;
    }
}

void LogManager::registerExitHandlers() {
    // 注册atexit处理函数（正常退出）
    std::atexit([]() {
        LogManager::flushAll();
    });
    
    // 注册信号处理函数（异常退出）
    // SIGTERM: 终止信号
    std::signal(SIGTERM, signalHandler);
    // SIGINT: 中断信号（Ctrl+C）
    std::signal(SIGINT, signalHandler);
    // SIGABRT: 异常终止
    std::signal(SIGABRT, signalHandler);
    
    // 注意：SIGKILL无法捕获，但其他信号都能确保日志落盘
}

} // namespace logger
} // namespace modules

