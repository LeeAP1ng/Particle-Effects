

#ifndef MODULES_LOGGER_INCLUDE_LOG_H
#define MODULES_LOGGER_INCLUDE_LOG_H

/**
 * @file log.h
 * @brief 日志系统统一对外接口
 * 
 * 这是用户唯一需要包含的头文件，内部实现完全隐藏。
 * 可以通过配置切换不同的日志库实现（如spdlog、glog等）。
 * 
 * 使用方式：
 *   1. #include "modules/logger/include/log.h"
 *   2. INIT_LOG();  // 可选，使用默认配置时可省略
 *   3. LOG_INFO("user") << "message";
 * 
 * 可靠性保证：
 *   - ERROR和CRITICAL级别日志自动flush，立即落盘
 *   - 程序退出时（正常/异常）自动flush所有日志
 *   - 用户无需手动调用LOG_FLUSH()，系统自动保证日志完整性
 */

// ========== 核心接口 ==========
#include "core/log_level.h"
#include "core/log_type.h"
#include "core/log_config.h"

// ========== 管理器 ==========
#include "managers/log_manager.h"
#include "managers/log_config_manager.h"

// ========== 流式接口 ==========
#include "internal/log_stream.h"

namespace modules {
namespace logger {

// 前向声明，用户不需要知道具体实现
// 所有实现细节都在内部

} // namespace logger
} // namespace modules

/**
 * @brief 初始化日志系统
 * 
 * 使用方式：
 *   INIT_LOG();                              // 使用默认配置
 *   INIT_LOG_WITH_CONFIG(config);            // 使用自定义配置
 */
#define INIT_LOG() \
    modules::logger::LogManager::init()

#define INIT_LOG_WITH_CONFIG(config) \
    modules::logger::LogManager::init(config)

/**
 * @brief 日志配置宏
 * 
 * 全局配置：
 *   LOG_SET_GLOBAL_DIR(dir)                 // 设置全局日志目录
 *   LOG_SET_GLOBAL_MAX_SIZE(mb)              // 设置全局最大文件大小（MB）
 *   LOG_SET_GLOBAL_MAX_COUNT(count)          // 设置全局最大文件数量
 *   LOG_SET_GLOBAL_MIN_LEVEL(level)          // 设置全局最低日志级别
 *   LOG_SET_GLOBAL_ENABLE_CONSOLE(enable)    // 设置全局是否输出到控制台
 * 
 * 类型配置：
 *   LOG_SET_TYPE_DIR(type, dir)              // 设置类型日志目录
 *   LOG_SET_TYPE_MAX_SIZE(type, mb)          // 设置类型最大文件大小
 *   LOG_SET_TYPE_MAX_COUNT(type, count)      // 设置类型最大文件数量
 *   LOG_SET_TYPE_MIN_LEVEL(type, level)      // 设置类型最低日志级别
 *   LOG_SET_TYPE_ENABLE_CONSOLE(type, enable) // 设置类型是否输出到控制台
 */
#define LOG_SET_GLOBAL_DIR(dir) \
    modules::logger::LogConfigManager::getInstance().setGlobalLogDir(dir)

#define LOG_SET_GLOBAL_MAX_SIZE(mb) \
    modules::logger::LogConfigManager::getInstance().setGlobalMaxFileSizeMB(mb)

#define LOG_SET_GLOBAL_MAX_COUNT(count) \
    modules::logger::LogConfigManager::getInstance().setGlobalMaxFileCount(count)

#define LOG_SET_GLOBAL_MIN_LEVEL(level) \
    modules::logger::LogConfigManager::getInstance().setGlobalMinLevel(level)

#define LOG_SET_GLOBAL_ENABLE_CONSOLE(enable) \
    modules::logger::LogConfigManager::getInstance().setGlobalEnableConsole(enable)

#define LOG_SET_TYPE_DIR(type, dir) \
    modules::logger::LogConfigManager::getInstance().setTypeLogDir(type, dir)

#define LOG_SET_TYPE_MAX_SIZE(type, mb) \
    modules::logger::LogConfigManager::getInstance().setTypeMaxFileSizeMB(type, mb)

#define LOG_SET_TYPE_MAX_COUNT(type, count) \
    modules::logger::LogConfigManager::getInstance().setTypeMaxFileCount(type, count)

#define LOG_SET_TYPE_MIN_LEVEL(type, level) \
    modules::logger::LogConfigManager::getInstance().setTypeMinLevel(type, level)

#define LOG_SET_TYPE_ENABLE_CONSOLE(type, enable) \
    modules::logger::LogConfigManager::getInstance().setTypeEnableConsole(type, enable)

/**
 * @brief 日志级别宏（支持自定义前缀）
 * 
 * 使用方式：
 *   LOG_DEBUG("user") << "Debug message: " << value;
 *   LOG_INFO("user") << "Info message: " << count;
 *   LOG_WARNING("exception") << "Warning: " << error_code;
 *   LOG_ERROR("exception") << "Error occurred: " << error_msg;
 *   LOG_CRITICAL("system") << "Critical error!";
 * 
 * 前缀可以是任意字符串，用于区分不同的日志模块：
 *   - "user" - 用户日志
 *   - "exception" - 异常日志
 *   - "system" - 系统日志
 *   - "custom_module" - 自定义模块日志
 *   - 等等
 * 
 * 可靠性保证：
 *   - ERROR和CRITICAL级别日志自动flush，立即落盘
 *   - 程序退出时（正常/异常）自动flush所有日志
 *   - 用户无需手动调用LOG_FLUSH()，系统自动保证日志完整性
 */
#define LOG_DEBUG(prefix) \
    modules::logger::LogStream( \
        modules::logger::LogLevel::DEBUG, \
        modules::logger::LogManager::getLogger(prefix))

#define LOG_INFO(prefix) \
    modules::logger::LogStream( \
        modules::logger::LogLevel::INFO, \
        modules::logger::LogManager::getLogger(prefix))

#define LOG_WARNING(prefix) \
    modules::logger::LogStream( \
        modules::logger::LogLevel::WARNING, \
        modules::logger::LogManager::getLogger(prefix))

#define LOG_ERROR(prefix) \
    modules::logger::LogStream( \
        modules::logger::LogLevel::ERROR, \
        modules::logger::LogManager::getLogger(prefix))

#define LOG_CRITICAL(prefix) \
    modules::logger::LogStream( \
        modules::logger::LogLevel::CRITICAL, \
        modules::logger::LogManager::getLogger(prefix))

/**
 * @brief 刷新日志缓冲区
 * 
 * 注意：通常不需要手动调用，系统会自动处理：
 *   - ERROR和CRITICAL级别日志自动flush
 *   - 程序退出时自动flush所有日志
 * 
 * 只有在特殊情况下需要立即确保日志写入时才调用此宏
 */
#define LOG_FLUSH() \
    modules::logger::LogManager::flushAll()

#endif // MODULES_LOGGER_INCLUDE_LOG_H

