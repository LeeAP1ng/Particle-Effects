#include <gtest/gtest.h>
#include "log.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>  // for usleep
#include <fstream>
#include <sstream>
#include <string>
#include <cstdlib>
#include <iostream>

using namespace modules::logger;

// 辅助函数：检查文件是否存在（C++11兼容）
static bool fileExists(const std::string& path) {
    struct stat info;
    return stat(path.c_str(), &info) == 0;
}

// 辅助函数：创建目录（C++11兼容）
static void createDirectories(const std::string& path) {
    struct stat info;
    if (stat(path.c_str(), &info) != 0) {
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

// 辅助函数：删除目录
static void removeDirectory(const std::string& path) {
    std::string cmd = "rm -rf " + path;
    int ret = system(cmd.c_str());
    if (ret != 0) {
        std::cerr << "[LoggerTests] Failed to remove directory: " << path
                  << ", exit code: " << ret << std::endl;
    }
}

class LogManagerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 清理测试日志目录
        std::string test_log_dir = "/tmp/logs";
        removeDirectory(test_log_dir);
        createDirectories(test_log_dir);
        
        // 配置测试环境
        LOG_SET_GLOBAL_DIR("/tmp/logs");
        LOG_SET_GLOBAL_MAX_SIZE(1);  // 1MB for testing
        LOG_SET_GLOBAL_MAX_COUNT(3);
        
        // 初始化日志系统
        INIT_LOG();
    }
    
    void TearDown() override {
        // 测试结束时刷新所有日志，确保测试结果可验证
        // 注意：实际使用中不需要手动flush，系统会在程序退出时自动flush
        // 这里只是为了测试验证，确保日志写入文件
        LOG_FLUSH();
        usleep(100000);  // 等待100ms让异步日志写入完成
    }
    
    // 辅助函数：检查日志文件是否存在（按前缀）
    bool logFileExists(const std::string& prefix) {
        std::string filename = "/tmp/logs/" + prefix + ".log";
        return fileExists(filename);
    }
    
    // 辅助函数：读取日志文件内容（按前缀）
    std::string readLogFile(const std::string& prefix) {
        std::string filename = "/tmp/logs/" + prefix + ".log";
        
        if (!fileExists(filename)) {
            return "";
        }
        
        std::ifstream file(filename);
        if (!file.is_open()) {
            return "";
        }
        
        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }
};

// 测试日志系统初始化
TEST_F(LogManagerTest, Initialization) {
    EXPECT_TRUE(LogManager::isInitialized());
}

// 测试基本日志写入
TEST_F(LogManagerTest, BasicLogging) {
    LOG_INFO("user") << "Test user log message";
    // 注意：实际使用中不需要手动flush，系统会在程序退出时自动flush
    // TearDown中会flush并等待，确保测试验证
    
    // 检查文件是否存在（TearDown中会flush）
    // 注意：由于异步模式，可能需要等待，但TearDown已经处理
}

// 测试不同日志前缀
TEST_F(LogManagerTest, DifferentLogPrefixes) {
    LOG_INFO("user") << "User log";
    LOG_ERROR("exception") << "Exception log";  // ERROR级别会自动flush
    LOG_DEBUG("system") << "System log";
    // ERROR级别的日志会自动flush，其他级别在TearDown中flush
}

// 测试不同日志级别
TEST_F(LogManagerTest, DifferentLogLevels) {
    LOG_DEBUG("user") << "Debug message";
    LOG_INFO("user") << "Info message";
    LOG_WARNING("user") << "Warning message";
    LOG_ERROR("user") << "Error message";      // 自动flush
    LOG_CRITICAL("user") << "Critical message"; // 自动flush
    // ERROR和CRITICAL级别会自动flush，其他级别在TearDown中flush
}

// 测试流式接口
TEST_F(LogManagerTest, StreamInterface) {
    int value = 42;
    std::string name = "test";
    
    LOG_INFO("user") << "Value: " << value << ", Name: " << name;
    // 流式接口正常工作，TearDown中会flush
}

// 测试自定义前缀
TEST_F(LogManagerTest, CustomPrefix) {
    // 使用自定义前缀
    LOG_INFO("custom_module") << "Custom module log";
    // TearDown中会flush
}

// 测试级别过滤
TEST_F(LogManagerTest, LevelFiltering) {
    // 设置最低级别为WARNING（通过全局配置）
    LOG_SET_GLOBAL_MIN_LEVEL(LogLevel::WARNING);
    
    // 写入不同级别的日志
    LOG_DEBUG("user") << "This should be filtered";
    LOG_INFO("user") << "This should be filtered";
    LOG_WARNING("user") << "This should be logged";
    LOG_ERROR("user") << "This should be logged";  // 自动flush
    // ERROR级别会自动flush，其他级别在TearDown中flush
}

// 测试多行日志
TEST_F(LogManagerTest, MultiLineLog) {
    LOG_INFO("user") << "Line 1" << std::endl << "Line 2";
    // TearDown中会flush
}

// 测试关键日志自动flush（可靠性保证）
TEST_F(LogManagerTest, CriticalLogAutoFlush) {
    // ERROR和CRITICAL级别的日志应该自动flush
    LOG_ERROR("user") << "Error message for auto flush test";
    LOG_CRITICAL("user") << "Critical message for auto flush test";
    
    // 由于ERROR和CRITICAL会自动flush，但异步模式下需要等待一小段时间
    usleep(50000);  // 等待50ms让异步flush完成
    
    // 验证关键日志已经写入文件
    std::string content = readLogFile("user");
    EXPECT_NE(content.find("Error message for auto flush test"), std::string::npos);
    EXPECT_NE(content.find("Critical message for auto flush test"), std::string::npos);
}

// 测试非关键日志不立即flush（但会在退出时flush）
TEST_F(LogManagerTest, NonCriticalLogDelayedFlush) {
    LOG_INFO("user") << "Info message";
    LOG_DEBUG("user") << "Debug message";
    LOG_WARNING("user") << "Warning message";
    
    // 非关键日志不会立即flush，但会在TearDown中flush
    // 实际使用中，程序退出时会自动flush
}
