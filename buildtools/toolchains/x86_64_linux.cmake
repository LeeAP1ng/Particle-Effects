# x86_64 Linux 工具链配置
# 适用于：Ubuntu 20.04 x86_64, GTX 1660

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

# 编译器配置
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)

# C++标准
# 注意：C标准设置为11，但很多三方库可能不需要C，所以不强制要求
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# C标准可选，避免编译器检测时的错误
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)

# 优化选项（平台相关）
set(CMAKE_C_FLAGS_RELEASE "-O3 -march=native -mtune=native" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -mtune=native" CACHE STRING "" FORCE)

# ====================================================
# 三方库安装路径配置（平台相关）
# ====================================================
# 根据平台选择不同的安装目录
# 结构：3rdparty/install/<platform>/
# 注意：CMAKE_SOURCE_DIR在3rdparty目录下指向3rdparty，需要向上查找项目根目录
get_filename_component(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}" DIRECTORY)
if(NOT PROJECT_ROOT_DIR)
    # 如果已经是根目录，使用当前目录
    set(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}")
endif()

set(THIRDPARTY_INSTALL_DIR "${PROJECT_ROOT_DIR}/3rdparty/install/x86_64" CACHE PATH "Third-party libraries install directory")
set(THIRDPARTY_BUILD_DIR "${PROJECT_ROOT_DIR}/3rdparty/build/x86_64" CACHE PATH "Third-party libraries build directory")
set(THIRDPARTY_SRC_DIR "${PROJECT_ROOT_DIR}/3rdparty/packages" CACHE PATH "Third-party libraries source directory")

# 设置CMake查找路径
set(CMAKE_PREFIX_PATH ${THIRDPARTY_INSTALL_DIR} CACHE PATH "")

# 平台标识
set(TARGET_PLATFORM "x86_64" CACHE STRING "Target platform")

# 输出信息
message(STATUS "=== Toolchain: x86_64 Linux (Native) ===")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Third-party install dir: ${THIRDPARTY_INSTALL_DIR}")
message(STATUS "Third-party build dir: ${THIRDPARTY_BUILD_DIR}")
message(STATUS "Third-party source dir: ${THIRDPARTY_SRC_DIR}")
message(STATUS "=========================================")

