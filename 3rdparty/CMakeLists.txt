cmake_minimum_required(VERSION 3.14)

# 注意：project()会在检测编译器时使用C标准
# 如果设置了CMAKE_C_STANDARD_REQUIRED ON，但编译器不支持，会报错
# 所以这里不指定C语言，只指定C++
project(ThirdPartyLibraries LANGUAGES CXX)

# 包含依赖配置
# 这个文件会根据当前toolchain设置的TARGET_PLATFORM
# 自动将库安装到对应的平台目录
include(dependencies.cmake)

# 导出配置信息
message(STATUS "")
message(STATUS "=== Third-party Libraries Summary ===")
message(STATUS "Platform: ${TARGET_PLATFORM}")
message(STATUS "Install path: ${THIRDPARTY_INSTALL_DIR}")
message(STATUS "Build path: ${THIRDPARTY_BUILD_DIR}")
message(STATUS "Source path: ${THIRDPARTY_SRC_DIR}")
message(STATUS "=====================================")
message(STATUS "")

