# Logger 模块

## 概述

日志模块提供了统一的日志接口，底层使用 spdlog 实现。支持多种日志类型和级别，支持灵活的配置，具备系统日志自记录能力。

## 特性

- ✅ **统一接口**：用户只需包含 `log.h` 一个头文件
- ✅ **多类型支持**：用户日志、异常日志、系统日志等
- ✅ **多级别支持**：DEBUG、INFO、WARNING、ERROR、CRITICAL
- ✅ **灵活配置**：支持全局配置和类型配置
- ✅ **系统日志**：自动记录日志系统自身状态
- ✅ **流式接口**：使用宏 `LOG_USER_INFO << "message"` 的方式
- ✅ **异步写入**：底层使用 spdlog 异步，不阻塞用户线程

## 快速开始

### 1. 包含头文件

```cpp
#include "modules/logger/include/log.h"
```

### 2. 初始化（可选）

```cpp
// 使用默认配置
INIT_LOG();

// 或使用自定义全局配置
LogConfig global_config;
global_config.log_dir = "logs";
global_config.max_file_size_mb = 20;
global_config.max_file_count = 10;
INIT_LOG_WITH_CONFIG(global_config);
```

### 3. 配置（可选）

```cpp
// 全局配置
LOG_SET_GLOBAL_DIR("logs");
LOG_SET_GLOBAL_MAX_SIZE(20);  // 20MB
LOG_SET_GLOBAL_MAX_COUNT(10); // 10个文件

// 类型配置（覆盖全局配置）
LOG_SET_TYPE_DIR(LogType::EXCEPTION, "logs/exception");
LOG_SET_TYPE_MAX_SIZE(LogType::EXCEPTION, 50);  // 异常日志50MB
LOG_SET_TYPE_MAX_COUNT(LogType::EXCEPTION, 20); // 异常日志20个文件
LOG_SET_TYPE_MIN_LEVEL(LogType::EXCEPTION, LogLevel::ERROR);
```

### 4. 使用日志

```cpp
// 用户日志
LOG_USER_INFO << "User logged in: " << user_id;
LOG_USER_ERROR << "User operation failed";

// 异常日志
LOG_EXCEPTION_ERROR << "Database connection failed: " << error_msg;
LOG_EXCEPTION_CRITICAL << "System critical error!";

// 系统日志
LOG_SYSTEM_DEBUG << "System initialized";
LOG_SYSTEM_WARNING << "High memory usage";

// 性能日志
LOG_PERFORMANCE_INFO << "Processing time: " << elapsed_ms << "ms";

// 刷新缓冲区
LOG_FLUSH();
```

## 完整示例

```cpp
#include "modules/logger/include/log.h"

using namespace modules::logger;

int main() {
    // 初始化
    INIT_LOG();
    
    // 配置
    LOG_SET_GLOBAL_DIR("logs");
    LOG_SET_GLOBAL_MAX_SIZE(20);
    LOG_SET_GLOBAL_MAX_COUNT(10);
    
    // 类型配置
    LOG_SET_TYPE_DIR(LogType::EXCEPTION, "logs/exception");
    LOG_SET_TYPE_MAX_SIZE(LogType::EXCEPTION, 50);
    LOG_SET_TYPE_MIN_LEVEL(LogType::EXCEPTION, LogLevel::ERROR);
    
    // 使用日志
    LOG_USER_INFO << "=== Application Started ===";
    LOG_USER_INFO << "Processing " << 1000 << " items";
    
    try {
        // 业务逻辑
        processData();
    } catch (const std::exception& e) {
        LOG_EXCEPTION_ERROR << "Error: " << e.what();
    }
    
    LOG_USER_INFO << "Application shutting down";
    LOG_FLUSH();
    
    return 0;
}
```

## 日志类型

- `LogType::USER` - 用户日志
- `LogType::EXCEPTION` - 异常日志
- `LogType::SYSTEM` - 系统日志
- `LogType::PERFORMANCE` - 性能日志
- `LogType::AUDIT` - 审计日志
- `LogType::DEBUG` - 调试日志

## 日志级别

- `LogLevel::DEBUG` - 调试信息
- `LogLevel::INFO` - 一般信息
- `LogLevel::WARNING` - 警告
- `LogLevel::ERROR` - 错误
- `LogLevel::CRITICAL` - 严重错误

## 配置项

| 配置项 | 默认值 | 说明 |
|--------|--------|------|
| `log_dir` | "logs" | 日志目录 |
| `max_file_size_mb` | 10 | 最大文件大小（MB） |
| `max_file_count` | 5 | 最大文件数量 |
| `min_level` | DEBUG | 最低日志级别 |
| `enable_console_output` | false | 是否输出到控制台 |
| `async_mode` | true | 是否异步写入 |

## 系统日志

日志系统会自动记录自身状态到 `logs/system/logger_system.log`：
- 初始化成功/失败
- 日志写入失败
- 配置错误
- 其他系统级错误

系统日志默认只记录 WARNING 及以上级别，用户不可见。

## 架构设计

```
用户代码
    ↓
log.h (统一对外接口)
    ↓
LogManager (日志管理器)
    ↓
LogConfigManager (配置管理器)
    ↓
SpdlogLogger (spdlog实现)
    ↓
spdlog (第三方库)
```

## 目录结构

```
modules/logger/
├── include/
│   ├── log.h                    # ⭐ 统一对外接口
│   ├── core/                    # 核心接口
│   ├── managers/                # 管理器
│   ├── implementations/         # 具体实现
│   └── internal/                # 内部工具
└── src/
    └── (对应实现文件)
```

## 编译

确保先编译三方库（包括spdlog）：

```bash
make deps    # 编译三方库
make x86_64  # 编译项目
```

## 注意事项

1. **初始化顺序**：可以在使用宏之前调用 `INIT_LOG()`，也可以不调用（使用默认配置）
2. **线程安全**：spdlog是线程安全的，可以在多线程环境中使用
3. **性能**：使用异步模式时，日志写入不会阻塞用户线程
4. **文件路径**：确保日志目录有写权限

