cmake_minimum_required(VERSION 3.14)

project(module_logger)

# Logger模块
# 统一对外接口，内部实现可切换（当前使用spdlog）

message(STATUS "Configuring Logger module")

# 收集所有源文件
file(GLOB_RECURSE LOGGER_SOURCES 
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_library(module_logger STATIC
    ${LOGGER_SOURCES}
)

target_include_directories(module_logger
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# C++11标准
target_compile_features(module_logger PUBLIC cxx_std_11)

# ====================================================
# 三方库查找
# ====================================================
set(_LOGGER_THIRDPARTY_CONFIG "")
set(_LOGGER_SEARCH_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
while(_LOGGER_SEARCH_DIR AND NOT _LOGGER_THIRDPARTY_CONFIG)
    set(_LOGGER_CANDIDATE "${_LOGGER_SEARCH_DIR}/3rdparty/ThirdPartyPaths.cmake")
    if(EXISTS "${_LOGGER_CANDIDATE}")
        set(_LOGGER_THIRDPARTY_CONFIG "${_LOGGER_CANDIDATE}")
    else()
        get_filename_component(_LOGGER_PARENT "${_LOGGER_SEARCH_DIR}" DIRECTORY)
        if(_LOGGER_PARENT STREQUAL _LOGGER_SEARCH_DIR)
            break()
        endif()
        set(_LOGGER_SEARCH_DIR "${_LOGGER_PARENT}")
    endif()
endwhile()

if(_LOGGER_THIRDPARTY_CONFIG)
    include("${_LOGGER_THIRDPARTY_CONFIG}")
endif()

if(NOT DEFINED THIRDPARTY_INSTALL_DIR)
    message(FATAL_ERROR
        "THIRDPARTY_INSTALL_DIR 未定义。请先在项目根目录执行3rdparty构建，"
        "或手动设置该变量指向有效的安装目录。")
endif()

get_filename_component(THIRDPARTY_INSTALL_DIR "${THIRDPARTY_INSTALL_DIR}" ABSOLUTE)

if(THIRDPARTY_INSTALL_DIR AND NOT THIRDPARTY_INSTALL_DIR IN_LIST CMAKE_PREFIX_PATH)
    list(APPEND CMAKE_PREFIX_PATH "${THIRDPARTY_INSTALL_DIR}")
endif()

message(STATUS "Logger third-party path: ${THIRDPARTY_INSTALL_DIR}")

# 链接spdlog（内部实现，使用PRIVATE不暴露给用户）
set(spdlog_DIR "${THIRDPARTY_INSTALL_DIR}/lib/cmake/spdlog")
get_filename_component(spdlog_DIR "${spdlog_DIR}" ABSOLUTE)
message(STATUS "-------------- > spdlog_DIR: ${spdlog_DIR}")
find_package(spdlog REQUIRED)
target_link_libraries(module_logger
    PRIVATE  # PRIVATE：不暴露给用户，用户代码不依赖spdlog
        spdlog::spdlog
)

message(STATUS "Logger module configured (internal: spdlog)")

# ====================================================
# 测试（可选）
# ====================================================
option(BUILD_LOGGER_TESTS "Build logger tests" ON)
if(BUILD_LOGGER_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
