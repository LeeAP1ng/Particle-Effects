# 日志系统可靠性保证

## 概述

日志系统是一个独立且高要求的系统，需要保证日志的**完整性**和**准确无丢失的落盘**。系统通过多层机制确保即使在异常情况下，日志也能正确记录和落盘。

## 可靠性保证机制

### 1. 关键日志自动刷新

**机制**：对于 `ERROR` 和 `CRITICAL` 级别的日志，系统会在记录后立即自动flush，确保关键日志立即落盘。

**实现位置**：
- `LogStream` 析构函数：检测到ERROR/CRITICAL级别时自动flush
- `SpdlogLogger`：配置spdlog的 `flush_on(err)` 和 `flush_on(critical)`

**效果**：
```cpp
LOG_USER_ERROR << "Critical error occurred";  // 自动flush，立即落盘
LOG_USER_CRITICAL << "System crash!";        // 自动flush，立即落盘
```

### 2. 程序退出时自动刷新

**双重保障机制**：

#### 2.1 全局析构器
- 使用静态全局对象 `LogManagerAutoFlusher`
- 程序正常退出时，全局对象析构，自动调用 `flushAll()`

#### 2.2 atexit注册
- 注册 `atexit` 处理函数
- 程序正常退出时（`exit()` 或 `main()` 返回），自动flush

#### 2.3 信号处理
- 注册信号处理函数：`SIGTERM`, `SIGINT`, `SIGABRT`
- 程序异常退出时（如Ctrl+C、kill命令），捕获信号并flush

**效果**：
- ✅ 正常退出：全局析构器 + atexit双重保障
- ✅ 异常退出：信号处理函数确保flush
- ✅ 崩溃退出：SIGABRT信号处理确保关键日志落盘

### 3. 异步模式可靠性配置

**阻塞策略**：
- 使用 `spdlog::async_overflow_policy::block`
- 当异步队列满时，阻塞调用线程而不是丢弃日志
- 确保**不丢失任何日志**

**队列大小**：
- 默认队列大小：8192
- 可根据需要调整（通过 `LogConfig::async_queue_size`）

**效果**：
- ✅ 队列满时阻塞，不丢失日志
- ✅ 异步写入，不阻塞用户线程（除非队列满）

### 4. 多线程安全

**线程安全保证**：
- `LogManager` 使用 `std::mutex` 保护共享状态
- `spdlog` 本身是线程安全的（使用 `_mt` 后缀的sink）
- 所有日志操作都是线程安全的

**效果**：
- ✅ 多线程并发写入日志，不会冲突
- ✅ 每个线程的日志都能正确记录

## 使用建议

### 1. 调用层只需要使用宏

```cpp
// ✅ 正确：直接使用宏，系统自动保证落盘
LOG_USER_INFO << "Application started";
LOG_USER_ERROR << "Error occurred";  // 自动flush

// ❌ 不需要：通常不需要手动flush
// LOG_FLUSH();  // 系统会自动处理
```

### 2. 关键日志自动处理

```cpp
// ERROR和CRITICAL级别的日志会自动flush
LOG_USER_ERROR << "Database connection failed";      // 自动flush
LOG_USER_CRITICAL << "System is shutting down";       // 自动flush

// 其他级别的日志会在程序退出时自动flush
LOG_USER_INFO << "Processing request";                // 退出时flush
LOG_USER_DEBUG << "Debug information";                // 退出时flush
```

### 3. 长时间运行的程序

对于长时间运行的程序，如果需要定期flush（可选）：

```cpp
// 在关键检查点手动flush（可选）
if (need_immediate_flush) {
    LOG_FLUSH();
}
```

但通常不需要，因为：
- ERROR/CRITICAL级别自动flush
- 程序退出时自动flush
- 异步队列有足够空间

## 可靠性测试场景

### 1. 正常退出
```cpp
int main() {
    INIT_LOG();
    LOG_USER_INFO << "Application started";
    // ... 业务逻辑 ...
    return 0;  // 自动flush
}
```

### 2. 异常退出（Ctrl+C）
```bash
# 运行程序
./app
# 按Ctrl+C，信号处理函数确保flush
```

### 3. 程序崩溃
```cpp
LOG_USER_ERROR << "About to crash";
abort();  // SIGABRT信号处理确保flush
```

### 4. 多线程并发
```cpp
// 多个线程同时写入日志
std::thread t1([]() { LOG_USER_INFO << "Thread 1"; });
std::thread t2([]() { LOG_USER_ERROR << "Thread 2 error"; });
// 所有日志都能正确记录
```

## 配置建议

### 高可靠性配置

```cpp
LogConfig config;
config.async_mode = true;           // 异步模式，不阻塞
config.async_queue_size = 16384;    // 增大队列，减少阻塞
config.max_file_size_mb = 50;       // 较大的文件大小
config.max_file_count = 10;         // 保留更多历史文件
INIT_LOG_WITH_CONFIG(config);
```

### 性能优先配置

```cpp
LogConfig config;
config.async_mode = true;
config.async_queue_size = 32768;   // 更大的队列
config.max_file_size_mb = 100;
INIT_LOG_WITH_CONFIG(config);
```

## 总结

日志系统通过以下机制保证可靠性：

1. ✅ **关键日志自动flush**：ERROR/CRITICAL级别立即落盘
2. ✅ **程序退出自动flush**：正常退出和异常退出都保证flush
3. ✅ **阻塞策略**：队列满时阻塞，不丢失日志
4. ✅ **多线程安全**：并发写入不会冲突
5. ✅ **用户无需关心**：调用层只需要使用宏，系统自动处理

**用户只需要使用宏记录日志，系统保证日志的完整性和准确无丢失的落盘。**

