# Logger 模块单元测试

## 概述

使用 GoogleTest (GTest) 框架编写的日志模块单元测试。

## 测试覆盖

### 1. 配置测试 (`test_log_config.cpp`)
- ✅ 默认配置测试
- ✅ 配置合并测试
- ✅ 全局配置管理
- ✅ 类型配置管理
- ✅ 便捷配置方法
- ✅ 批量配置

### 2. 日志管理器测试 (`test_log_manager.cpp`)
- ✅ 日志系统初始化
- ✅ 基本日志写入
- ✅ 不同日志类型
- ✅ 不同日志级别
- ✅ 流式接口
- ✅ 类型配置覆盖
- ✅ 级别过滤
- ✅ 多行日志
- ✅ 日志刷新

### 3. 流式接口测试 (`test_log_stream.cpp`)
- ✅ 基本流式输出
- ✅ 多个值连接
- ✅ 流操作符（std::endl）
- ✅ 空消息处理
- ✅ 不同级别
- ✅ 数值类型

## 编译和运行

### 1. 编译三方库（包括GTest）

```bash
# 在项目根目录
make deps    # 编译所有三方库，包括GTest
```

### 2. 编译项目（包含测试）

```bash
# 编译项目（默认会编译测试）
make x86_64

# 或者只编译测试
cd build/x86_64
cmake --build . --target logger_tests
```

### 3. 运行测试

```bash
# 方式1：使用ctest
cd build/x86_64
ctest -R LoggerTests -V

# 方式2：直接运行可执行文件
cd build/x86_64
./modules/logger/tests/logger_tests

# 方式3：运行所有测试
cd build/x86_64
ctest
```

### 4. 查看详细输出

```bash
./modules/logger/tests/logger_tests --gtest_color=yes
```

## 测试输出

测试会在 `test_logs/` 目录下生成测试日志文件：
- `test_logs/user.log` - 用户日志
- `test_logs/exception.log` - 异常日志
- `test_logs/system.log` - 系统日志
- 等等

测试完成后可以选择保留或删除这些文件用于检查。

## 禁用测试

如果不想编译测试，可以在CMake配置时禁用：

```bash
cd build/x86_64
cmake -DBUILD_LOGGER_TESTS=OFF ../..
```

## 添加新测试

在相应的测试文件中添加新的 `TEST_F` 或 `TEST` 用例：

```cpp
TEST_F(LogManagerTest, NewTestName) {
    // 测试代码
    LOG_USER_INFO << "Test message";
    LOG_FLUSH();
    
    // 断言
    EXPECT_TRUE(logFileExists(LogType::USER));
}
```

## 注意事项

1. **测试隔离**：每个测试用例都会清理并重新创建测试日志目录
2. **C++11兼容**：测试代码使用POSIX API而非std::filesystem，确保C++11兼容
3. **异步模式**：测试中日志可能使用异步模式，需要调用 `LOG_FLUSH()` 确保写入
4. **文件检查**：某些测试需要检查文件内容，确保在 `LOG_FLUSH()` 之后检查

