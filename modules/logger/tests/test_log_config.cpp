#include <gtest/gtest.h>
#include "core/log_config.h"
#include "core/log_type.h"
#include "managers/log_config_manager.h"

using namespace modules::logger;

class LogConfigTest : public ::testing::Test {
protected:
    void SetUp() override {
        // 每个测试前重置配置管理器
        // 注意：由于是单例，这里只是清理配置
        auto& mgr = LogConfigManager::getInstance();
        LogConfig default_config;
        mgr.setGlobalConfig(default_config);
    }
    
    void TearDown() override {
        // 清理测试后的状态
    }
};

// 测试默认配置
TEST_F(LogConfigTest, DefaultConfig) {
    LogConfig config;
    
    EXPECT_EQ(config.log_dir, "logs");
    EXPECT_EQ(config.max_file_size_mb, 10);
    EXPECT_EQ(config.max_file_count, 5);
    EXPECT_EQ(config.min_level, LogLevel::DEBUG);
    EXPECT_FALSE(config.enable_console_output);
    EXPECT_TRUE(config.enable_file_output);
    EXPECT_TRUE(config.async_mode);
}

// 测试配置合并
TEST_F(LogConfigTest, ConfigMerge) {
    LogConfig base;
    base.log_dir = "logs/base";
    base.max_file_size_mb = 10;
    
    LogConfig override;
    override.log_dir = "logs/override";
    override.max_file_size_mb = 20;
    override.enable_console_output = true;
    
    base.merge(override);
    
    EXPECT_EQ(base.log_dir, "logs/override");
    EXPECT_EQ(base.max_file_size_mb, 20);
    EXPECT_TRUE(base.enable_console_output);
}

// 测试配置管理器全局配置
TEST_F(LogConfigTest, ConfigManagerGlobalConfig) {
    auto& mgr = LogConfigManager::getInstance();
    
    LogConfig config;
    config.log_dir = "test_logs";
    config.max_file_size_mb = 15;
    mgr.setGlobalConfig(config);
    
    const LogConfig& retrieved = mgr.getGlobalConfig();
    EXPECT_EQ(retrieved.log_dir, "test_logs");
    EXPECT_EQ(retrieved.max_file_size_mb, 15);
}

// 测试配置管理器类型配置
TEST_F(LogConfigTest, ConfigManagerTypeConfig) {
    auto& mgr = LogConfigManager::getInstance();
    
    // 设置全局配置
    LogConfig global_config;
    global_config.log_dir = "test_logs";
    global_config.max_file_size_mb = 10;
    mgr.setGlobalConfig(global_config);
    
    // 设置类型配置
    LogConfig type_config;
    type_config.log_dir = "test_logs/exception";
    type_config.max_file_size_mb = 50;
    mgr.setTypeConfig(LogType::EXCEPTION, type_config);
    
    // 获取最终配置（应该合并全局和类型配置）
    LogConfig final_config = mgr.getFinalConfig(LogType::EXCEPTION);
    EXPECT_EQ(final_config.log_dir, "test_logs/exception");
    EXPECT_EQ(final_config.max_file_size_mb, 50);
    EXPECT_EQ(final_config.max_file_count, 5);  // 来自全局配置
}

// 测试便捷配置方法
TEST_F(LogConfigTest, ConfigManagerConvenienceMethods) {
    auto& mgr = LogConfigManager::getInstance();
    
    mgr.setGlobalLogDir("test_logs");
    mgr.setGlobalMaxFileSizeMB(20);
    mgr.setGlobalMaxFileCount(10);
    mgr.setGlobalMinLevel(LogLevel::INFO);
    
    const LogConfig& config = mgr.getGlobalConfig();
    EXPECT_EQ(config.log_dir, "test_logs");
    EXPECT_EQ(config.max_file_size_mb, 20);
    EXPECT_EQ(config.max_file_count, 10);
    EXPECT_EQ(config.min_level, LogLevel::INFO);
}

// 测试类型便捷配置方法
TEST_F(LogConfigTest, ConfigManagerTypeConvenienceMethods) {
    auto& mgr = LogConfigManager::getInstance();
    
    mgr.setTypeLogDir(LogType::USER, "test_logs/user");
    mgr.setTypeMaxFileSizeMB(LogType::USER, 15);
    mgr.setTypeMaxFileCount(LogType::USER, 8);
    mgr.setTypeMinLevel(LogType::USER, LogLevel::WARNING);
    
    LogConfig final_config = mgr.getFinalConfig(LogType::USER);
    EXPECT_EQ(final_config.log_dir, "test_logs/user");
    EXPECT_EQ(final_config.max_file_size_mb, 15);
    EXPECT_EQ(final_config.max_file_count, 8);
    EXPECT_EQ(final_config.min_level, LogLevel::WARNING);
}

// 测试批量配置
TEST_F(LogConfigTest, ConfigManagerBatchConfigure) {
    auto& mgr = LogConfigManager::getInstance();
    
    mgr.configureType(
        LogType::EXCEPTION,
        "test_logs/exception",  // dir
        50,                      // max_size_mb
        20,                      // max_count
        LogLevel::ERROR,         // min_level
        true                     // enable_console
    );
    
    LogConfig final_config = mgr.getFinalConfig(LogType::EXCEPTION);
    EXPECT_EQ(final_config.log_dir, "test_logs/exception");
    EXPECT_EQ(final_config.max_file_size_mb, 50);
    EXPECT_EQ(final_config.max_file_count, 20);
    EXPECT_EQ(final_config.min_level, LogLevel::ERROR);
    EXPECT_TRUE(final_config.enable_console_output);
}

