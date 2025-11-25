cmake_minimum_required(VERSION 3.14)

# Logger模块测试
message(STATUS "Configuring Logger tests")

# ====================================================
# 查找GTest
# ====================================================
set(_LOGGER_TEST_THIRDPARTY_CONFIG "")
set(_LOGGER_TEST_SEARCH_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
while(_LOGGER_TEST_SEARCH_DIR AND NOT _LOGGER_TEST_THIRDPARTY_CONFIG)
    set(_LOGGER_TEST_CANDIDATE "${_LOGGER_TEST_SEARCH_DIR}/3rdparty/ThirdPartyPaths.cmake")
    if(EXISTS "${_LOGGER_TEST_CANDIDATE}")
        set(_LOGGER_TEST_THIRDPARTY_CONFIG "${_LOGGER_TEST_CANDIDATE}")
    else()
        get_filename_component(_LOGGER_TEST_PARENT "${_LOGGER_TEST_SEARCH_DIR}" DIRECTORY)
        if(_LOGGER_TEST_PARENT STREQUAL _LOGGER_TEST_SEARCH_DIR)
            break()
        endif()
        set(_LOGGER_TEST_SEARCH_DIR "${_LOGGER_TEST_PARENT}")
    endif()
endwhile()

if(_LOGGER_TEST_THIRDPARTY_CONFIG)
    include("${_LOGGER_TEST_THIRDPARTY_CONFIG}")
endif()

if(NOT DEFINED THIRDPARTY_INSTALL_DIR)
    message(FATAL_ERROR
        "THIRDPARTY_INSTALL_DIR 未定义。请先在项目根目录执行3rdparty构建。")
endif()

get_filename_component(THIRDPARTY_INSTALL_DIR "${THIRDPARTY_INSTALL_DIR}" ABSOLUTE)

if(THIRDPARTY_INSTALL_DIR AND NOT THIRDPARTY_INSTALL_DIR IN_LIST CMAKE_PREFIX_PATH)
    list(APPEND CMAKE_PREFIX_PATH "${THIRDPARTY_INSTALL_DIR}")
endif()

# 查找GTest
set(GTest_DIR "${THIRDPARTY_INSTALL_DIR}/lib/cmake/GTest")
get_filename_component(GTest_DIR "${GTest_DIR}" ABSOLUTE)
message(STATUS "GTest search path: ${GTest_DIR}")

find_package(GTest REQUIRED)
message(STATUS "GTest found: ${GTEST_LIBRARIES}")

# ====================================================
# 测试可执行文件
# ====================================================
add_executable(logger_tests
    test_main.cpp
    test_log_config.cpp
    test_log_manager.cpp
    test_log_stream.cpp
)

target_include_directories(logger_tests
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_link_libraries(logger_tests
    PRIVATE
        module_logger
        GTest::gtest
        GTest::gtest_main
        GTest::gmock
)

# C++11标准
target_compile_features(logger_tests PUBLIC cxx_std_11)

# 启用测试
enable_testing()
add_test(NAME LoggerTests COMMAND logger_tests)

message(STATUS "Logger tests configured")

