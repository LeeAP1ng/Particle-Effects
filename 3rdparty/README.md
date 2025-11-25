# 三方库管理说明

## 目录结构

```
3rdparty/
├── packages/              # 下载的源码包（所有平台共享）
│   ├── spdlog/
│   ├── json/
│   └── glm/
│
├── build/                # 编译中间文件（按平台分离）
│   ├── x86/             # x86平台的编译文件
│   ├── x86_64/          # x86_64平台的编译文件
│   └── arm/             # ARM平台的编译文件
│
└── install/             # 安装目录（按平台分离）
    ├── x86/             # x86平台的安装文件
    │   ├── include/     # 头文件
    │   ├── lib/         # 库文件
    │   └── bin/         # 可执行文件
    ├── x86_64/          # x86_64平台的安装文件
    │   ├── include/
    │   ├── lib/
    │   └── bin/
    └── arm/             # ARM平台的安装文件
        ├── include/
        ├── lib/
        └── bin/
```

## 工作原理

1. **平台选择**：通过 `make x86_64` 等命令选择平台
2. **Toolchain配置**：toolchain文件设置 `THIRDPARTY_INSTALL_DIR` 路径
3. **自动安装**：三方库自动编译并安装到对应平台目录
4. **隔离编译**：不同平台的库互不干扰

## 使用示例

```bash
# 为x86_64平台编译三方库
make x86_64
# 库会安装到: 3rdparty/install/x86_64/

# 为x86平台编译三方库
make x86
# 库会安装到: 3rdparty/install/x86/

# 清理特定平台的库
make clean-deps-platform PLATFORM=x86_64
```

## 添加新库

在 `dependencies.cmake` 中添加：

```cmake
add_third_party_library(
    NAME my_lib
    GIT_REPO https://github.com/user/my_lib.git
    GIT_TAG v1.0.0
    CMAKE_ARGS
        -DBUILD_TESTS=OFF
)
```

## 优势

- ✅ 多平台支持：同一源码，不同平台编译到不同目录
- ✅ 隔离性：不同平台的库互不干扰
- ✅ 可复用：源码只下载一次，编译到多个平台
- ✅ 易清理：可以单独清理某个平台的库

