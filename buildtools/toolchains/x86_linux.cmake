# x86 (32-bit) Linux 工具链配置
# 注意：需要安装32位开发工具链

set(CMAKE_SYSTEM_NAME Linux)
set(CMAKE_SYSTEM_PROCESSOR i686)

# 编译器配置
set(CMAKE_C_COMPILER gcc)
set(CMAKE_CXX_COMPILER g++)

# C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# C标准可选，避免编译器检测时的错误
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)

# 32位编译标志
set(CMAKE_C_FLAGS "-m32" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "-m32" CACHE STRING "" FORCE)
set(CMAKE_LINKER_FLAGS "-m32" CACHE STRING "" FORCE)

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

set(THIRDPARTY_INSTALL_DIR "${PROJECT_ROOT_DIR}/3rdparty/install/x86" CACHE PATH "Third-party libraries install directory")
set(THIRDPARTY_BUILD_DIR "${PROJECT_ROOT_DIR}/3rdparty/build/x86" CACHE PATH "Third-party libraries build directory")
set(THIRDPARTY_SRC_DIR "${PROJECT_ROOT_DIR}/3rdparty/packages" CACHE PATH "Third-party libraries source directory")

# 设置CMake查找路径
set(CMAKE_PREFIX_PATH ${THIRDPARTY_INSTALL_DIR} CACHE PATH "")

# 平台标识
set(TARGET_PLATFORM "x86" CACHE STRING "Target platform")

# 检查是否支持32位编译
execute_process(
    COMMAND ${CMAKE_C_COMPILER} -m32 -dumpversion
    OUTPUT_QUIET
    ERROR_QUIET
    RESULT_VARIABLE HAS_32BIT
)

if(NOT HAS_32BIT EQUAL 0)
    message(WARNING 
        "32-bit compilation may not be supported!\n"
        "Install 32-bit development packages:\n"
        "  sudo apt-get install gcc-multilib g++-multilib"
    )
endif()

# 输出信息
message(STATUS "=== Toolchain: x86 (32-bit) Linux ===")
message(STATUS "C Compiler: ${CMAKE_C_COMPILER} -m32")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER} -m32")
message(STATUS "Third-party install dir: ${THIRDPARTY_INSTALL_DIR}")
message(STATUS "Third-party build dir: ${THIRDPARTY_BUILD_DIR}")
message(STATUS "=====================================")

