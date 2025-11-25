# 三方库依赖配置文件
# 在这里集中管理所有三方库
# 根据平台自动安装到对应的目录

# 包含三方库管理模块
# 注意：CMAKE_SOURCE_DIR在3rdparty目录下指向3rdparty，需要向上查找项目根目录
get_filename_component(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}" DIRECTORY)
if(NOT PROJECT_ROOT_DIR)
    set(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}")
endif()

list(APPEND CMAKE_MODULE_PATH "${PROJECT_ROOT_DIR}/buildtools/cmake")
include(ThirdPartyManager)

message(STATUS "=== Configuring third-party libraries for ${TARGET_PLATFORM} ===")

# ====================================================
# spdlog - 日志库
# ====================================================
add_third_party_library(
    NAME spdlog
    GIT_REPO https://github.com/gabime/spdlog.git
    GIT_TAG v1.12.0
    CMAKE_ARGS
        -DSPDLOG_BUILD_SHARED=OFF
        -DSPDLOG_BUILD_EXAMPLE=OFF
        -DSPDLOG_BUILD_TESTS=OFF
        -DSPDLOG_ENABLE_PCH=ON
)

# ====================================================
# nlohmann/json - JSON库 (header-only)
# ====================================================
add_header_only_library(
    json
    https://github.com/nlohmann/json.git
    v3.11.2
)

# # ====================================================
# # GLM - 数学库 (header-only)
# # ====================================================
# add_header_only_library(
#     glm
#     https://github.com/g-truc/glm.git
#     0.9.9.8
# )

# ====================================================
# cpp-httplib - HTTP服务器库
# ====================================================
add_third_party_library(
    NAME httplib
    GIT_REPO https://github.com/yhirose/cpp-httplib.git
    GIT_TAG v0.14.3
    CMAKE_ARGS
        -DHTTPLIB_BUILD_TESTS=OFF
        -DHTTPLIB_REQUIRE_OPENSSL=OFF
)

# ====================================================
# GoogleTest - 单元测试框架
# ====================================================
add_third_party_library(
    NAME googletest
    GIT_REPO https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    CMAKE_ARGS
        -DCMAKE_CXX_STANDARD=11
        -DBUILD_GMOCK=ON
        -DINSTALL_GTEST=ON
        -Dgtest_build_tests=OFF
        -Dgtest_build_samples=OFF
)

# ====================================================
# 添加新库示例：
# ====================================================
# add_third_party_library(
#     NAME my_new_lib
#     GIT_REPO https://github.com/user/my_new_lib.git
#     GIT_TAG v1.0.0
#     CMAKE_ARGS
#         -DBUILD_TESTS=OFF
#         -DBUILD_EXAMPLES=OFF
# )

message(STATUS "=== Third-party libraries configured ===")
message(STATUS "All libraries installed to: ${THIRDPARTY_INSTALL_DIR}")

