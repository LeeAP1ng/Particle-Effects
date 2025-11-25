#include <gtest/gtest.h>
#include "internal/log_stream.h"
#include "core/logger.h"
#include "core/log_level.h"
#include <sstream>
#include <memory>

using namespace modules::logger;

// Mock Logger for testing
class MockLogger : public ILogger {
public:
    std::vector<std::pair<LogLevel, std::string>> logged_messages;
    int flush_count = 0;  // 记录flush调用次数
    
    void log(LogLevel level, const std::string& message) override {
        logged_messages.push_back({level, message});
    }
    
    void flush() override {
        flush_count++;
    }
    
    void clear() {
        logged_messages.clear();
        flush_count = 0;
    }
};

class LogStreamTest : public ::testing::Test {
protected:
    void SetUp() override {
        mock_logger_ = std::make_shared<MockLogger>();
    }
    
    void TearDown() override {
        mock_logger_->clear();
    }
    
    std::shared_ptr<MockLogger> mock_logger_;
};

// 测试基本流式输出
TEST_F(LogStreamTest, BasicStreamOutput) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        stream << "Test message";
    }  // stream析构时自动记录日志
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    EXPECT_EQ(mock_logger_->logged_messages[0].first, LogLevel::INFO);
    EXPECT_EQ(mock_logger_->logged_messages[0].second, "Test message");
}

// 测试多个值连接
TEST_F(LogStreamTest, MultipleValues) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        stream << "Value: " << 42 << ", Name: " << "test";
    }
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    EXPECT_NE(mock_logger_->logged_messages[0].second.find("Value: 42"), std::string::npos);
    EXPECT_NE(mock_logger_->logged_messages[0].second.find("Name: test"), std::string::npos);
}

// 测试std::endl
TEST_F(LogStreamTest, StreamManipulators) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        stream << "Line 1" << std::endl << "Line 2";
    }
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    std::string content = mock_logger_->logged_messages[0].second;
    EXPECT_NE(content.find("Line 1"), std::string::npos);
    EXPECT_NE(content.find("Line 2"), std::string::npos);
}

// 测试空消息不记录
TEST_F(LogStreamTest, EmptyMessage) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        // 不写入任何内容
    }
    
    // 空消息不应该被记录
    EXPECT_EQ(mock_logger_->logged_messages.size(), 0);
}

// 测试不同级别
TEST_F(LogStreamTest, DifferentLevels) {
    {
        LogStream stream1(LogLevel::DEBUG, mock_logger_);
        stream1 << "Debug message";
    }
    
    {
        LogStream stream2(LogLevel::ERROR, mock_logger_);
        stream2 << "Error message";
    }
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 2);
    EXPECT_EQ(mock_logger_->logged_messages[0].first, LogLevel::DEBUG);
    EXPECT_EQ(mock_logger_->logged_messages[0].second, "Debug message");
    EXPECT_EQ(mock_logger_->logged_messages[1].first, LogLevel::ERROR);
    EXPECT_EQ(mock_logger_->logged_messages[1].second, "Error message");
}

// 测试ERROR级别自动flush（可靠性保证）
TEST_F(LogStreamTest, ErrorLevelAutoFlush) {
    {
        LogStream stream(LogLevel::ERROR, mock_logger_);
        stream << "Error message";
    }  // 析构时应该自动flush
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    EXPECT_EQ(mock_logger_->logged_messages[0].first, LogLevel::ERROR);
    EXPECT_EQ(mock_logger_->logged_messages[0].second, "Error message");
    // ERROR级别应该自动flush
    EXPECT_GE(mock_logger_->flush_count, 1);
}

// 测试CRITICAL级别自动flush（可靠性保证）
TEST_F(LogStreamTest, CriticalLevelAutoFlush) {
    {
        LogStream stream(LogLevel::CRITICAL, mock_logger_);
        stream << "Critical message";
    }  // 析构时应该自动flush
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    EXPECT_EQ(mock_logger_->logged_messages[0].first, LogLevel::CRITICAL);
    EXPECT_EQ(mock_logger_->logged_messages[0].second, "Critical message");
    // CRITICAL级别应该自动flush
    EXPECT_GE(mock_logger_->flush_count, 1);
}

// 测试非关键级别不自动flush
TEST_F(LogStreamTest, NonCriticalLevelNoAutoFlush) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        stream << "Info message";
    }  // 析构时不应该自动flush
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    EXPECT_EQ(mock_logger_->logged_messages[0].first, LogLevel::INFO);
    EXPECT_EQ(mock_logger_->logged_messages[0].second, "Info message");
    // INFO级别不应该自动flush
    EXPECT_EQ(mock_logger_->flush_count, 0);
}

// 测试数值类型
TEST_F(LogStreamTest, NumericTypes) {
    {
        LogStream stream(LogLevel::INFO, mock_logger_);
        stream << "Int: " << 42 
               << ", Float: " << 3.14 
               << ", Bool: " << true;
    }
    
    ASSERT_EQ(mock_logger_->logged_messages.size(), 1);
    std::string content = mock_logger_->logged_messages[0].second;
    EXPECT_NE(content.find("Int: 42"), std::string::npos);
    EXPECT_NE(content.find("Float: 3.14"), std::string::npos);
    EXPECT_NE(content.find("Bool: 1"), std::string::npos);
}
