# 三方库管理模块 - 模块化函数
# 自动下载、编译、安装到平台特定目录

include(FetchContent)

# 确保使用toolchain中定义的路径（如果已定义）
# 如果toolchain已经设置了这些变量，就使用toolchain的值
# 否则，计算项目根目录并设置默认路径
if(NOT DEFINED THIRDPARTY_INSTALL_DIR)
    # 计算项目根目录（3rdparty的父目录）
    get_filename_component(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}" DIRECTORY ABSOLUTE)
    if(NOT PROJECT_ROOT_DIR)
        set(PROJECT_ROOT_DIR "${CMAKE_SOURCE_DIR}")
    endif()
    
    # 获取平台标识（如果toolchain已设置）
    if(NOT DEFINED TARGET_PLATFORM)
        set(TARGET_PLATFORM "x86_64")  # 默认值
    endif()
    
    set(THIRDPARTY_INSTALL_DIR "${PROJECT_ROOT_DIR}/3rdparty/install/${TARGET_PLATFORM}")
    set(THIRDPARTY_BUILD_DIR "${PROJECT_ROOT_DIR}/3rdparty/build/${TARGET_PLATFORM}")
    set(THIRDPARTY_SRC_DIR "${PROJECT_ROOT_DIR}/3rdparty/packages")
endif()

get_filename_component(THIRDPARTY_INSTALL_DIR "${THIRDPARTY_INSTALL_DIR}" ABSOLUTE)
get_filename_component(THIRDPARTY_BUILD_DIR "${THIRDPARTY_BUILD_DIR}" ABSOLUTE)
get_filename_component(THIRDPARTY_SRC_DIR "${THIRDPARTY_SRC_DIR}" ABSOLUTE)

if(NOT DEFINED PROJECT_ROOT_DIR)
    # 退化情况下，根据安装路径推断项目根目录：install/x -> install -> 3rdparty -> root
    get_filename_component(_THIRDPARTY_PARENT "${THIRDPARTY_INSTALL_DIR}" DIRECTORY)        # .../install
    get_filename_component(_THIRDPARTY_GRAND "${_THIRDPARTY_PARENT}" DIRECTORY)             # .../3rdparty
    get_filename_component(PROJECT_ROOT_DIR "${_THIRDPARTY_GRAND}" DIRECTORY)               # .../root
endif()

# 确保目录存在
file(MAKE_DIRECTORY ${THIRDPARTY_SRC_DIR})
file(MAKE_DIRECTORY ${THIRDPARTY_BUILD_DIR})
file(MAKE_DIRECTORY ${THIRDPARTY_INSTALL_DIR})

if(PROJECT_ROOT_DIR AND EXISTS "${PROJECT_ROOT_DIR}/3rdparty")
    # 导出统一的第三方路径配置，供下游模块引用
    set(THIRDPARTY_PATH_EXPORT_FILE "${PROJECT_ROOT_DIR}/3rdparty/ThirdPartyPaths.cmake")
    configure_file(
        "${CMAKE_CURRENT_LIST_DIR}/ThirdPartyPaths.cmake.in"
        "${THIRDPARTY_PATH_EXPORT_FILE}"
        @ONLY
    )
endif()

message(STATUS "=== Third-party Library Manager ===")
message(STATUS "Platform: ${TARGET_PLATFORM}")
message(STATUS "Source dir:  ${THIRDPARTY_SRC_DIR}")
message(STATUS "Build dir:   ${THIRDPARTY_BUILD_DIR}")
message(STATUS "Install dir: ${THIRDPARTY_INSTALL_DIR}")
message(STATUS "===================================")

# ====================================================
# 函数：检查库是否已安装
# ====================================================
function(is_library_installed LIB_NAME RESULT_VAR)
    set(INCLUDE_DIR "${THIRDPARTY_INSTALL_DIR}/include")
    set(LIB_DIR "${THIRDPARTY_INSTALL_DIR}/lib")
    
    # 检查头文件和库文件
    if(EXISTS "${INCLUDE_DIR}/${LIB_NAME}" OR 
       EXISTS "${LIB_DIR}/lib${LIB_NAME}.a" OR 
       EXISTS "${LIB_DIR}/lib${LIB_NAME}.so" OR
       EXISTS "${LIB_DIR}/${LIB_NAME}.lib")
        set(${RESULT_VAR} TRUE PARENT_SCOPE)
        message(STATUS "✓ ${LIB_NAME} is already installed at ${THIRDPARTY_INSTALL_DIR}")
    else()
        set(${RESULT_VAR} FALSE PARENT_SCOPE)
        message(STATUS "✗ ${LIB_NAME} is not installed")
    endif()
endfunction()

# ====================================================
# 函数：添加三方库（通用版本）
# 用法：
#   add_third_party_library(
#       NAME spdlog
#       GIT_REPO https://github.com/gabime/spdlog.git
#       GIT_TAG v1.12.0
#       CMAKE_ARGS
#           -DSPDLOG_BUILD_TESTS=OFF
#       HEADER_ONLY FALSE
#   )
# ====================================================
function(add_third_party_library)
    set(options HEADER_ONLY)
    set(oneValueArgs NAME GIT_REPO GIT_TAG CHECK_INCLUDE CHECK_LIB)
    set(multiValueArgs CMAKE_ARGS)
    
    cmake_parse_arguments(LIB "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})
    
    if(NOT DEFINED LIB_NAME)
        message(FATAL_ERROR "NAME is required for add_third_party_library")
    endif()
    
    # 设置路径
    set(SRC_DIR "${THIRDPARTY_SRC_DIR}/${LIB_NAME}")
    set(BUILD_DIR "${THIRDPARTY_BUILD_DIR}/${LIB_NAME}")
    set(INSTALL_DIR "${THIRDPARTY_INSTALL_DIR}")
    
    # 检查是否已安装
    is_library_installed(${LIB_NAME} ALREADY_INSTALLED)
    
    if(NOT ALREADY_INSTALLED)
        message(STATUS "Building ${LIB_NAME} for platform ${TARGET_PLATFORM}...")
        
        # 检查源码是否存在
        if(NOT EXISTS "${SRC_DIR}/.git" AND NOT EXISTS "${SRC_DIR}/CMakeLists.txt")
            message(STATUS "Downloading ${LIB_NAME} from ${LIB_GIT_REPO}...")
            
            execute_process(
                COMMAND git clone --depth 1 --branch ${LIB_GIT_TAG} ${LIB_GIT_REPO} ${SRC_DIR}
                RESULT_VARIABLE GIT_RESULT
                OUTPUT_QUIET
                ERROR_QUIET
            )
            
            if(NOT GIT_RESULT EQUAL 0)
                message(FATAL_ERROR "Failed to download ${LIB_NAME} from ${LIB_GIT_REPO}")
            endif()
            
            message(STATUS "✓ ${LIB_NAME} downloaded to ${SRC_DIR}")
        else()
            message(STATUS "✓ ${LIB_NAME} source already exists at ${SRC_DIR}")
        endif()
        
        # 如果是header-only库，直接复制头文件
        if(LIB_HEADER_ONLY)
            # GLM特殊处理：头文件在根目录的glm/文件夹中
            if(LIB_NAME STREQUAL "glm" AND EXISTS "${SRC_DIR}/glm")
                file(COPY ${SRC_DIR}/glm/ DESTINATION ${INSTALL_DIR}/include/)
                message(STATUS "✓ ${LIB_NAME} headers (glm/) copied to ${INSTALL_DIR}/include")
            # nlohmann/json：头文件在include/或single_include/
            elseif(LIB_NAME STREQUAL "json")
                if(EXISTS "${SRC_DIR}/single_include/nlohmann")
                    file(COPY ${SRC_DIR}/single_include/nlohmann/ DESTINATION ${INSTALL_DIR}/include/)
                    message(STATUS "✓ ${LIB_NAME} headers (single_include/nlohmann/) copied to ${INSTALL_DIR}/include")
                elseif(EXISTS "${SRC_DIR}/include/nlohmann")
                    file(COPY ${SRC_DIR}/include/nlohmann/ DESTINATION ${INSTALL_DIR}/include/)
                    message(STATUS "✓ ${LIB_NAME} headers (include/nlohmann/) copied to ${INSTALL_DIR}/include")
                else()
                    message(FATAL_ERROR "Cannot find nlohmann/json include directory")
                endif()
            # 标准结构：include/目录
            elseif(EXISTS "${SRC_DIR}/include")
                file(COPY ${SRC_DIR}/include/ DESTINATION ${INSTALL_DIR}/include/)
                message(STATUS "✓ ${LIB_NAME} headers (include/) copied to ${INSTALL_DIR}/include")
            # 标准结构：single_include/目录
            elseif(EXISTS "${SRC_DIR}/single_include")
                file(COPY ${SRC_DIR}/single_include/ DESTINATION ${INSTALL_DIR}/include/)
                message(STATUS "✓ ${LIB_NAME} headers (single_include/) copied to ${INSTALL_DIR}/include")
            # 尝试查找任何包含头文件的目录
            else()
                # 列出可能的目录结构
                message(STATUS "Searching for header files in ${SRC_DIR}...")
                file(GLOB POSSIBLE_DIRS "${SRC_DIR}/*")
                foreach(DIR ${POSSIBLE_DIRS})
                    if(IS_DIRECTORY ${DIR})
                        get_filename_component(DIR_NAME ${DIR} NAME)
                        message(STATUS "  Found directory: ${DIR_NAME}")
                    endif()
                endforeach()
                message(FATAL_ERROR "Cannot find include directory for header-only library ${LIB_NAME}.\n"
                    "Expected one of: include/, single_include/, or ${LIB_NAME}/")
            endif()
        else()
            # 构建库
            file(MAKE_DIRECTORY ${BUILD_DIR})
            
            # 检查是否存在旧的CMakeCache.txt，如果路径不匹配则删除
            set(CACHE_FILE "${BUILD_DIR}/CMakeCache.txt")
            if(EXISTS ${CACHE_FILE})
                # 读取CMakeCache.txt检查路径是否匹配
                file(READ ${CACHE_FILE} CACHE_CONTENT)
                string(FIND "${CACHE_CONTENT}" "${SRC_DIR}" PATH_MATCH)
                if(PATH_MATCH EQUAL -1)
                    message(STATUS "Detected path mismatch in ${LIB_NAME} cache, cleaning...")
                    file(REMOVE_RECURSE ${BUILD_DIR})
                    file(MAKE_DIRECTORY ${BUILD_DIR})
                endif()
            endif()
            
            # 准备CMake参数
            set(CMAKE_ARGS_LIST
                -S ${SRC_DIR}
                -B ${BUILD_DIR}
                -DCMAKE_INSTALL_PREFIX=${INSTALL_DIR}
                -DCMAKE_BUILD_TYPE=Release
            )
            
            # 如果指定了toolchain，传递它
            if(CMAKE_TOOLCHAIN_FILE)
                list(APPEND CMAKE_ARGS_LIST -DCMAKE_TOOLCHAIN_FILE=${CMAKE_TOOLCHAIN_FILE})
            endif()
            
            # 添加用户指定的参数
            list(APPEND CMAKE_ARGS_LIST ${LIB_CMAKE_ARGS})
            
            # 配置CMake
            message(STATUS "Configuring ${LIB_NAME}...")
            execute_process(
                COMMAND ${CMAKE_COMMAND} ${CMAKE_ARGS_LIST}
                RESULT_VARIABLE CONFIG_RESULT
                OUTPUT_VARIABLE CONFIG_OUTPUT
                ERROR_VARIABLE CONFIG_ERROR
            )
            
            if(NOT CONFIG_RESULT EQUAL 0)
                message(WARNING "Failed to configure ${LIB_NAME}, cleaning cache and retrying...")
                # 清理缓存并重试
                file(REMOVE_RECURSE ${BUILD_DIR})
                file(MAKE_DIRECTORY ${BUILD_DIR})
                
                execute_process(
                    COMMAND ${CMAKE_COMMAND} ${CMAKE_ARGS_LIST}
                    RESULT_VARIABLE CONFIG_RESULT2
                    OUTPUT_VARIABLE CONFIG_OUTPUT2
                    ERROR_VARIABLE CONFIG_ERROR2
                )
                
                if(NOT CONFIG_RESULT2 EQUAL 0)
                    message(FATAL_ERROR "Failed to configure ${LIB_NAME} after cache cleanup:\n${CONFIG_ERROR2}\n${CONFIG_OUTPUT2}")
                endif()
            endif()
            
            # 编译
            message(STATUS "Building ${LIB_NAME}...")
            execute_process(
                COMMAND ${CMAKE_COMMAND} --build ${BUILD_DIR} --parallel
                RESULT_VARIABLE BUILD_RESULT
                OUTPUT_QUIET
            )
            
            if(NOT BUILD_RESULT EQUAL 0)
                message(FATAL_ERROR "Failed to build ${LIB_NAME}")
            endif()
            
            # 安装
            message(STATUS "Installing ${LIB_NAME} to ${INSTALL_DIR}...")
            execute_process(
                COMMAND ${CMAKE_COMMAND} --install ${BUILD_DIR}
                RESULT_VARIABLE INSTALL_RESULT
                OUTPUT_QUIET
            )
            
            if(NOT INSTALL_RESULT EQUAL 0)
                message(FATAL_ERROR "Failed to install ${LIB_NAME}")
            endif()
            
            message(STATUS "✓ ${LIB_NAME} built and installed successfully")
        endif()
    endif()
    
    # 创建导入目标（供项目使用）
    if(NOT TARGET ${LIB_NAME}::${LIB_NAME})
        add_library(${LIB_NAME}::${LIB_NAME} INTERFACE IMPORTED)
        target_include_directories(${LIB_NAME}::${LIB_NAME} 
            INTERFACE ${INSTALL_DIR}/include
        )
        
        if(NOT LIB_HEADER_ONLY)
            target_link_directories(${LIB_NAME}::${LIB_NAME} 
                INTERFACE ${INSTALL_DIR}/lib
            )
            target_link_libraries(${LIB_NAME}::${LIB_NAME} 
                INTERFACE ${LIB_NAME}
            )
        endif()
    endif()
endfunction()

# ====================================================
# 简化版函数：添加header-only库
# ====================================================
function(add_header_only_library NAME GIT_REPO GIT_TAG)
    add_third_party_library(
        NAME ${NAME}
        GIT_REPO ${GIT_REPO}
        GIT_TAG ${GIT_TAG}
        HEADER_ONLY
    )
endfunction()

