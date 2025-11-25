cmake_minimum_required(VERSION 3.14)

project(ParticleEffects VERSION 1.0.0 LANGUAGES CXX)

# C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ====================================================
# CUDA配置（项目级别，可选）
# ====================================================

option(ENABLE_CUDA "Enable CUDA support" ON)

if(ENABLE_CUDA)
    # 首先尝试查找nvcc可执行文件
    find_program(CUDA_NVCC_EXECUTABLE nvcc
        PATHS
            /usr/local/cuda/bin
            /usr/local/cuda-12.0/bin
            /usr/local/cuda-12.1/bin
            /usr/local/cuda-12.2/bin
            /usr/local/cuda-12.3/bin
            /usr/local/cuda-12.4/bin
            /usr/local/cuda-12.5/bin
            /usr/local/cuda-12.6/bin
            /usr/local/cuda-12.7/bin
            /usr/local/cuda-12.8/bin
            /usr/local/cuda-11.0/bin
            /usr/local/cuda-11.1/bin
            /usr/local/cuda-11.2/bin
            /usr/local/cuda-11.3/bin
            /usr/local/cuda-11.4/bin
            /usr/local/cuda-11.5/bin
            /usr/local/cuda-11.6/bin
            /usr/local/cuda-11.7/bin
            /usr/local/cuda-11.8/bin
            $ENV{CUDA_PATH}/bin
            $ENV{CUDA_HOME}/bin
        NO_DEFAULT_PATH
    )
    
    # 如果没找到，尝试在PATH中查找
    if(NOT CUDA_NVCC_EXECUTABLE)
        find_program(CUDA_NVCC_EXECUTABLE nvcc)
    endif()
    
    if(CUDA_NVCC_EXECUTABLE)
        # 获取CUDA根目录
        get_filename_component(CUDA_BIN_DIR ${CUDA_NVCC_EXECUTABLE} DIRECTORY)
        get_filename_component(CUDA_ROOT_DIR ${CUDA_BIN_DIR} DIRECTORY)
        
        # 设置CUDA路径
        set(CUDAToolkit_ROOT ${CUDA_ROOT_DIR} CACHE PATH "CUDA Toolkit root directory")
        set(CMAKE_CUDA_COMPILER ${CUDA_NVCC_EXECUTABLE})
        
        # 启用CUDA语言
        enable_language(CUDA)
        
        # 获取CUDA版本
        execute_process(
            COMMAND ${CUDA_NVCC_EXECUTABLE} --version
            OUTPUT_VARIABLE CUDA_VERSION_OUTPUT
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )
        
        # 提取版本号
        string(REGEX MATCH "release ([0-9]+\\.[0-9]+)" CUDA_VERSION_MATCH ${CUDA_VERSION_OUTPUT})
        if(CUDA_VERSION_MATCH)
            string(REGEX REPLACE "release ([0-9]+\\.[0-9]+)" "\\1" CUDA_VERSION ${CUDA_VERSION_MATCH})
        endif()
        
        message(STATUS "CUDA found: ${CUDA_VERSION}")
        message(STATUS "CUDA Toolkit: ${CUDA_ROOT_DIR}")
        message(STATUS "CUDA Compiler: ${CUDA_NVCC_EXECUTABLE}")
        
        # 设置CUDA架构（根据你的GPU：GTX 1660 = 7.5）
        # 可以支持多个架构（多GPU项目）
        set(CMAKE_CUDA_ARCHITECTURES "75" CACHE STRING "CUDA architectures")
        
        # CUDA编译选项
        set(CMAKE_CUDA_STANDARD 11)
        set(CMAKE_CUDA_FLAGS_RELEASE "-O3 -use_fast_math")
        
        message(STATUS "CUDA Architectures: ${CMAKE_CUDA_ARCHITECTURES}")
        message(STATUS "CUDA enabled for particle acceleration")
    else()
        message(WARNING "")
        message(WARNING "==========================================")
        message(WARNING "CUDA not found!")
        message(WARNING "==========================================")
        message(WARNING "To install CUDA Toolkit:")
        message(WARNING "  1. Official: https://developer.nvidia.com/cuda-downloads")
        message(WARNING "  2. Tsinghua Mirror: https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/")
        message(WARNING "  3. USTC Mirror: https://mirrors.ustc.edu.cn/nvidia-cuda/")
        message(WARNING "")
        message(WARNING "After installation, set CUDAToolkit_ROOT:")
        message(WARNING "  cmake -DCUDAToolkit_ROOT=/usr/local/cuda-12.8 ..")
        message(WARNING "")
        message(WARNING "Disabling CUDA support for now...")
        message(WARNING "==========================================")
        message(WARNING "")
        set(ENABLE_CUDA OFF)
    endif()
else()
    message(STATUS "CUDA support disabled by user")
endif()

# ====================================================
# 平台信息
# ====================================================
message(STATUS "=== Particle Effects Project ===")
message(STATUS "Platform: ${TARGET_PLATFORM}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "CUDA: ${ENABLE_CUDA}")

# ====================================================
# 输出目录
# ====================================================
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ====================================================
# 三方库路径配置
# ====================================================
# 使用toolchain中定义的路径（如果已定义）
if(DEFINED THIRDPARTY_INSTALL_DIR)
    set(CMAKE_PREFIX_PATH ${THIRDPARTY_INSTALL_DIR} CACHE PATH "")
    message(STATUS "Third-party libraries path: ${THIRDPARTY_INSTALL_DIR}")
else()
    # 如果没有定义，使用默认路径
    if(DEFINED TARGET_PLATFORM)
        set(THIRDPARTY_INSTALL_DIR "${CMAKE_SOURCE_DIR}/3rdparty/install/${TARGET_PLATFORM}")
    else()
        set(THIRDPARTY_INSTALL_DIR "${CMAKE_SOURCE_DIR}/3rdparty/install/x86_64")
    endif()
    set(CMAKE_PREFIX_PATH ${THIRDPARTY_INSTALL_DIR} CACHE PATH "")
    message(STATUS "Third-party libraries path (default): ${THIRDPARTY_INSTALL_DIR}")
endif()

# ====================================================
# 添加子模块
# ====================================================
add_subdirectory(modules)
add_subdirectory(backend)

message(STATUS "=== Configuration complete ===")

