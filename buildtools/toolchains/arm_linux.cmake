# ARM Linux 交叉编译工具链配置
# 需要安装交叉编译工具链

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR arm)

# 交叉编译工具前缀（根据实际安装调整）
set(CROSS_COMPILE "arm-linux-gnueabihf-")

# 检查工具链是否存在
find_program(ARM_CC ${CROSS_COMPILE}gcc)
if(NOT ARM_CC)
    message(WARNING 
        "ARM cross-compilation toolchain not found!\n"
        "Install: sudo apt-get install gcc-arm-linux-gnueabihf g++-arm-linux-gnueabihf"
    )
else()
    set(CMAKE_C_COMPILER ${CROSS_COMPILE}gcc)
    set(CMAKE_CXX_COMPILER ${CROSS_COMPILE}g++)
endif()

# C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# C标准可选，避免编译器检测时的错误
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)

# ARM特定flags
set(CMAKE_C_FLAGS "-march=armv7-a -mfpu=neon" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "-march=armv7-a -mfpu=neon" CACHE STRING "" FORCE)

# 优化选项
set(CMAKE_C_FLAGS_RELEASE "-O3" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS_RELEASE "-O3" CACHE STRING "" FORCE)

# ====================================================
# 三方库安装路径配置（平台相关）
# ====================================================
# 注意：CMAKE_SOURCE_DIR在3rdparty目录下指向3rdparty，需要向上查找项目根目录
get_filename_component(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}" DIRECTORY)
if(NOT PROJECT_ROOT_DIR)
    set(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}")
endif()

set(THIRDPARTY_INSTALL_DIR "${PROJECT_ROOT_DIR}/3rdparty/install/arm" CACHE PATH "Third-party libraries install directory")
set(THIRDPARTY_BUILD_DIR "${PROJECT_ROOT_DIR}/3rdparty/build/arm" CACHE PATH "Third-party libraries build directory")
set(THIRDPARTY_SRC_DIR "${PROJECT_ROOT_DIR}/3rdparty/packages" CACHE PATH "Third-party libraries source directory")

# 设置CMake查找路径
set(CMAKE_PREFIX_PATH ${THIRDPARTY_INSTALL_DIR} CACHE PATH "")

# 平台标识
set(TARGET_PLATFORM "arm" CACHE STRING "Target platform")

# 输出信息
message(STATUS "=== Toolchain: ARM Linux (Cross-compile) ===")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "Third-party install dir: ${THIRDPARTY_INSTALL_DIR}")
message(STATUS "Third-party build dir: ${THIRDPARTY_BUILD_DIR}")
message(STATUS "=============================================")

