# 目录结构
```Shell
Particle-Effects/
│
├── backend/                      # 后端C++/CUDA代码
│   ├── src/                      # 源代码文件
│   │   ├── main.cpp             # 主程序入口
│   │   ├── particle_system.cpp  # 粒子系统实现
│   │   ├── particle_system.cu   # CUDA内核实现
│   │   ├── renderer.cpp         # 渲染逻辑
│   │   └── http_server.cpp      # HTTP服务器（用于前后端通信）
│   │
│   └── include/                  # 头文件
│       ├── particle_system.h
│       ├── renderer.h
│       ├── http_server.h
│       └── cuda_utils.h
│
├── frontend/                     # 前端Web界面
│   ├── index.html               # 主页面
│   ├── css/                     # 样式文件
│   │   └── style.css
│   ├── js/                      # JavaScript代码
│   │   ├── main.js             # 主逻辑
│   │   ├── particle_visualizer.js  # 粒子可视化
│   │   └── api_client.js       # 后端API调用
│   └── assets/                  # 静态资源
│       └── images/
│
├── 3rdparty/                    # 第三方库（注意拼写）
│   ├── json/                    # JSON库（如nlohmann/json）
│   ├── httplib/                 # HTTP服务器库（如cpp-httplib）
│   └── glm/                     # 数学库（OpenGL Mathematics）
│
├── build/                       # 构建输出目录
│   ├── bin/                     # 可执行文件
│   ├── obj/                     # 目标文件
│   └── lib/                     # 库文件
│
├── docs/                        # 文档
│   ├── API.md                   # API文档
│   ├── CUDA_GUIDE.md           # CUDA实现说明
│   └── images/                  # 文档图片
│
├── tests/                       # 测试代码
│   ├── test_particle_system.cpp
│   └── test_cuda_kernels.cu
│
├── scripts/                     # 辅助脚本
│   ├── setup.sh                # 环境设置
│   └── run_server.sh           # 启动服务器
│
├── CMakeLists.txt              # CMake配置文件
├── Makefile                    # Make构建文件
├── README.md                   # 项目说明
├── .gitignore                  # Git忽略文件
└── LICENSE                     # 许可证
```

# 系统架构图
## 整体系统架构（三层架构）
```Shell
┌─────────────────────────────────────────────────────────────┐
│                      前端层 (Frontend)                       │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐       │
│  │ UI Controller│  │  Visualizer  │  │  API Client  │       │
│  └──────┬───────┘  └──────┬───────┘  └──────┬───────┘       │
│         └──────────────────┴─────────────────┘              │
└────────────────────────┬────────────────────────────────────┘
                         │ HTTP/WebSocket
┌────────────────────────┴────────────────────────────────────┐
│                    应用层 (Application)                      │
│  ┌──────────────┐  ┌──────────────┐  ┌──────────────┐       │
│  │ HTTP Server  │  │ API Handler  │  │ Data Manager │       │
│  └──────┬───────┘  └──────┬───────┘  └──────┬───────┘       │
│         └──────────────────┴─────────────────┘              │
└────────────────────────┬────────────────────────────────────┘
                         │ 接口调用
┌────────────────────────┴────────────────────────────────────┐
│                    核心层 (Core Engine)                      │
│  ┌───────────────────────────────────────────────────┐      │
│  │            Particle System (抽象接口)               │     │
│  └───────────┬───────────────────────┬────────────────┘     │
│              │                       │                      │
│  ┌───────────▼──────────┐  ┌────────▼──────────┐            │
│  │ CPU Particle Engine │  │ GPU Particle Engine│            │
│  └──────────────────────┘  └────────┬───────────┘           │
│                                     │                       │
│                            ┌────────▼───────────┐           │
│                            │  CUDA Kernels      │           │
│                            └────────────────────┘           │
└─────────────────────────────────────────────────────────────┘
```

## 核心模块架构（重点：抽象与扩展）
```Shell
┌──────────────────────────────────────────────────────────────┐
│                      抽象层设计                                │
└──────────────────────────────────────────────────────────────┘

                    IParticleSystem (接口)
                            ▲
                            │
        ┌───────────────────┼───────────────────┐
        │                   │                   │
 CPUParticleSystem  GPUParticleSystem  HybridParticleSystem
        │                   │                   │
        └───────────────────┼───────────────────┘
                            │
                    ┌───────┴───────┐
                    │               │
            IEmitter (接口)    IForce (接口)
                    │               │
        ┌───────────┼─────┐    ┌────┼─────────┐
        │           │     │    │    │         │
  PointEmitter  BoxEmitter  Gravity Wind  Vortex
   SphereEmitter            Attraction


                    IRenderer (接口)
                            ▲
                            │
        ┌───────────────────┼───────────────────┐
        │                   │                   │
  OpenGLRenderer    VulkanRenderer    DataExporter
                                           │
                                    (JSON/Binary输出)
```