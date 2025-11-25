cmake_minimum_required(VERSION 3.14)

# Modules子模块
message(STATUS "=== Configuring Modules ===")

# 添加logger模块
add_subdirectory(logger)

# 未来可以添加更多模块
# add_subdirectory(config)
# add_subdirectory(timer)
# add_subdirectory(memory)

message(STATUS "=== Modules configured ===")

