# ====================================================
# Particle Effects - Multi-platform Build System
# ====================================================

# 默认平台（你的系统是x86_64）
PLATFORM ?= x86_64
BUILD_TYPE ?= Release

# 构建目录
BUILD_DIR = build/$(PLATFORM)

# 工具链文件映射
ifeq ($(PLATFORM),x86)
    TOOLCHAIN_FILE = buildtools/toolchains/x86_linux.cmake
else ifeq ($(PLATFORM),x86_64)
    TOOLCHAIN_FILE = buildtools/toolchains/x86_64_linux.cmake
else ifeq ($(PLATFORM),arm)
    TOOLCHAIN_FILE = buildtools/toolchains/arm_linux.cmake
else
    $(error Unknown platform: $(PLATFORM). Use x86, x86_64, or arm)
endif

# 颜色输出
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
NC = \033[0m

.PHONY: all x86 x86_64 arm clean clean-all deps help

# ====================================================
# 默认目标（x86_64，适合你的系统）
# ====================================================
all: x86_64

# ====================================================
# 平台特定目标
# ====================================================

x86:
	@echo "$(GREEN)Building for x86 (32-bit) platform$(NC)"
	@echo "$(YELLOW)Third-party libraries will be installed to: 3rdparty/install/x86$(NC)"
	@$(MAKE) build PLATFORM=x86

x86_64:
	@echo "$(GREEN)Building for x86_64 (64-bit) platform$(NC)"
	@echo "$(YELLOW)Third-party libraries will be installed to: 3rdparty/install/x86_64$(NC)"
	@$(MAKE) build PLATFORM=x86_64

arm:
	@echo "$(GREEN)Building for ARM platform (cross-compile)$(NC)"
	@echo "$(YELLOW)Third-party libraries will be installed to: 3rdparty/install/arm$(NC)"
	@$(MAKE) build PLATFORM=arm

# CUDA构建（x86_64 + CUDA）
cuda:
	@echo "$(GREEN)Building with CUDA support for GTX 1660$(NC)"
	@$(MAKE) build PLATFORM=x86_64 ENABLE_CUDA=ON

# ====================================================
# 构建流程
# ====================================================

# 配置三方库（会根据PLATFORM选择安装目录）
# 使用独立的构建目录避免缓存冲突
deps:
	@echo "$(YELLOW)Configuring third-party libraries for $(PLATFORM)$(NC)"
	@echo "$(YELLOW)Install directory: 3rdparty/install/$(PLATFORM)$(NC)"
	@mkdir -p $(BUILD_DIR)/3rdparty
	@cd $(BUILD_DIR)/3rdparty && \
		cmake ../../../3rdparty \
			-DCMAKE_TOOLCHAIN_FILE=../../../$(TOOLCHAIN_FILE) \
			-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
			$(if $(ENABLE_CUDA),-DENABLE_CUDA=ON,)
	@echo "$(GREEN)✓ Dependencies configured for $(PLATFORM)$(NC)"

# 配置项目
config: deps
	@echo "$(YELLOW)Configuring project for $(PLATFORM)$(NC)"
	@mkdir -p $(BUILD_DIR)
	@cd $(BUILD_DIR) && \
		cmake ../.. \
			-DCMAKE_TOOLCHAIN_FILE=../../$(TOOLCHAIN_FILE) \
			-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
			$(if $(ENABLE_CUDA),-DENABLE_CUDA=ON,)
	@echo "$(GREEN)✓ Project configured$(NC)"

# 编译
build: config
	@echo "$(YELLOW)Building project for $(PLATFORM)$(NC)"
	@cmake --build $(BUILD_DIR) --parallel $$(nproc)
	@echo "$(GREEN)✓ Build complete!$(NC)"
	@echo "$(GREEN)Binary: $(BUILD_DIR)/backend/particle_server$(NC)"
	@echo "$(GREEN)Third-party libs: 3rdparty/install/$(PLATFORM)$(NC)"

# 快速编译（不重新配置）
fast-build:
	@echo "$(YELLOW)Fast building for $(PLATFORM)$(NC)"
	@cmake --build $(BUILD_DIR) --parallel $$(nproc)

# ====================================================
# 运行
# ====================================================

run:
	@echo "$(GREEN)Running particle server ($(PLATFORM))$(NC)"
	@$(BUILD_DIR)/backend/particle_server

# ====================================================
# 清理
# ====================================================

clean:
	@echo "$(YELLOW)Cleaning build directory for $(PLATFORM)$(NC)"
	@rm -rf $(BUILD_DIR)
	@echo "$(GREEN)✓ Clean complete$(NC)"

# 清理CMake缓存（解决缓存冲突问题）
clean-cache:
	@echo "$(YELLOW)Cleaning CMake cache for $(PLATFORM)$(NC)"
	@rm -rf $(BUILD_DIR)/CMakeCache.txt
	@rm -rf $(BUILD_DIR)/CMakeFiles
	@rm -rf $(BUILD_DIR)/3rdparty/CMakeCache.txt
	@rm -rf $(BUILD_DIR)/3rdparty/CMakeFiles
	@echo "$(GREEN)✓ Cache cleaned$(NC)"

clean-all:
	@echo "$(RED)Cleaning all build directories$(NC)"
	@rm -rf build/
	@echo "$(GREEN)✓ All builds cleaned$(NC)"

clean-deps:
	@echo "$(RED)Cleaning all third-party libraries$(NC)"
	@echo "$(YELLOW)This will remove:$(NC)"
	@echo "$(YELLOW)  - 3rdparty/packages (source code)$(NC)"
	@echo "$(YELLOW)  - 3rdparty/build (build files)$(NC)"
	@echo "$(YELLOW)  - 3rdparty/install (installed libraries)$(NC)"
	@rm -rf 3rdparty/packages
	@rm -rf 3rdparty/build
	@rm -rf 3rdparty/install
	@echo "$(GREEN)✓ Dependencies cleaned$(NC)"

# 深度清理（包括所有CMake缓存，解决路径不匹配问题）
clean-deep:
	@echo "$(RED)Deep cleaning (removes all caches and build artifacts)$(NC)"
	@rm -rf build/
	@rm -rf 3rdparty/packages
	@rm -rf 3rdparty/build
	@rm -rf 3rdparty/install
	@find . -name "CMakeCache.txt" -type f -delete
	@find . -name "CMakeFiles" -type d -exec rm -rf {} + 2>/dev/null || true
	@echo "$(GREEN)✓ Deep clean complete$(NC)"

# 清理特定平台的依赖
clean-deps-platform:
	@echo "$(RED)Cleaning third-party libraries for $(PLATFORM)$(NC)"
	@rm -rf 3rdparty/build/$(PLATFORM)
	@rm -rf 3rdparty/install/$(PLATFORM)
	@echo "$(GREEN)✓ Dependencies for $(PLATFORM) cleaned$(NC)"

# ====================================================
# 帮助信息
# ====================================================

help:
	@echo "$(GREEN)Particle Effects Build System$(NC)"
	@echo ""
	@echo "$(YELLOW)Platform targets (your system: x86_64 Ubuntu 20.04):$(NC)"
	@echo "  make x86_64       - Build for x86_64 (64-bit, default, recommended)"
	@echo "  make x86          - Build for x86 (32-bit, requires multilib)"
	@echo "  make arm          - Build for ARM (cross-compile)"
	@echo "  make cuda         - Build with CUDA support (GTX 1660)"
	@echo ""
	@echo "$(YELLOW)Third-party library directories:$(NC)"
	@echo "  x86_64:  3rdparty/install/x86_64/"
	@echo "  x86:     3rdparty/install/x86/"
	@echo "  arm:     3rdparty/install/arm/"
	@echo ""
	@echo "$(YELLOW)Build commands:$(NC)"
	@echo "  make deps         - Configure third-party libraries (auto-selects platform dir)"
	@echo "  make config       - Configure project"
	@echo "  make build        - Full build (deps + config + compile)"
	@echo "  make fast-build   - Quick rebuild without reconfiguring"
	@echo ""
	@echo "$(YELLOW)Run:$(NC)"
	@echo "  make run          - Run the particle server"
	@echo ""
	@echo "$(YELLOW)Clean:$(NC)"
	@echo "  make clean              - Clean current platform build"
	@echo "  make clean-cache        - Clean CMake cache (fix cache conflicts)"
	@echo "  make clean-all          - Clean all platform builds"
	@echo "  make clean-deps         - Remove ALL third-party libraries"
	@echo "  make clean-deps-platform - Remove third-party libs for current platform"
	@echo "  make clean-deep         - Deep clean (removes all caches, fixes path issues)"
	@echo ""
	@echo "$(YELLOW)Examples:$(NC)"
	@echo "  make x86_64                    # Default build"
	@echo "  make cuda                      # With CUDA"
	@echo "  make x86_64 BUILD_TYPE=Debug   # Debug build"
	@echo "  make clean-deps-platform       # Clean deps for current platform"

