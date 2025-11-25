#include <gtest/gtest.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <cstdlib>
#include <iostream>
#include <string>

// 辅助函数：递归创建目录（C++11兼容）
static void createDirectories(const std::string& path) {
    struct stat info;
    if (stat(path.c_str(), &info) != 0) {
        // 目录不存在，递归创建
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

// 辅助函数：删除目录（简单实现）
static void removeDirectory(const std::string& path) {
    std::string cmd = "rm -rf " + path;
    int ret = system(cmd.c_str());
    if (ret != 0) {
        std::cerr << "[LoggerTests] Failed to remove directory: " << path
                  << ", exit code: " << ret << std::endl;
    }
}

// 测试前清理日志目录
class LoggerTestEnvironment : public ::testing::Environment {
public:
    void SetUp() override {
        // 清理测试日志目录
        std::string test_log_dir = "/tmp/logs";
        removeDirectory(test_log_dir);
        createDirectories(test_log_dir);
    }
    
    void TearDown() override {
        // 测试后可以选择清理或保留日志文件用于检查
        // removeDirectory("/tmp/logs");
    }
};

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    
    // 注册全局测试环境
    ::testing::AddGlobalTestEnvironment(new LoggerTestEnvironment);
    
    return RUN_ALL_TESTS();
}
