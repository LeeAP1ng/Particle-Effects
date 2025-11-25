# CUDA Toolkit 安装指南

## 系统信息

- **GPU**: NVIDIA GeForce GTX 1660
- **驱动版本**: 570.181
- **CUDA版本**: 12.8 (驱动支持)

## 官方下载地址

### 1. NVIDIA 官网
- **地址**: https://developer.nvidia.com/cuda-downloads
- **选择**: Linux → x86_64 → Ubuntu → 20.04 → deb (network)

### 2. 中国镜像（推荐）

#### 清华大学镜像
- **地址**: https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/
- **说明**: 速度较快，包含所有CUDA版本

#### 中科大镜像
- **地址**: https://mirrors.ustc.edu.cn/nvidia-cuda/
- **说明**: 备用镜像

## 安装步骤（Ubuntu 20.04）

### 方法1：使用deb包安装（推荐）

```bash
# 1. 下载CUDA 12.8（根据你的驱动版本）
wget https://developer.download.nvidia.com/compute/cuda/repos/ubuntu2004/x86_64/cuda-ubuntu2004.pin

# 2. 移动到apt配置目录
sudo mv cuda-ubuntu2004.pin /etc/apt/preferences.d/cuda-repository-pin-600

# 3. 下载deb包
wget https://developer.download.nvidia.com/compute/cuda/12.8.0/local_installers/cuda-repo-ubuntu2004-12-8-local_12.8.0-560.27.03-1_amd64.deb

# 4. 安装
sudo dpkg -i cuda-repo-ubuntu2004-12-8-local_12.8.0-560.27.03-1_amd64.deb
sudo cp /var/cuda-repo-ubuntu2004-12-8-local/cuda-*-keyring.gpg /usr/share/keyrings/
sudo apt-get update
sudo apt-get -y install cuda-toolkit-12-8

# 5. 添加到PATH
echo 'export PATH=/usr/local/cuda-12.8/bin:$PATH' >> ~/.bashrc
echo 'export LD_LIBRARY_PATH=/usr/local/cuda-12.8/lib64:$LD_LIBRARY_PATH' >> ~/.bashrc
source ~/.bashrc

# 6. 验证安装
nvcc --version
```

### 方法2：使用runfile安装

```bash
# 1. 下载runfile
wget https://developer.download.nvidia.com/compute/cuda/12.8.0/local_installers/cuda_12.8.0_560.27.03_linux.run

# 2. 运行安装程序
sudo sh cuda_12.8.0_560.27.03_linux.run

# 3. 按照提示安装（选择不安装驱动，因为已经安装了）
```

### 方法3：使用清华镜像（国内推荐）

```bash
# 1. 添加清华镜像源
wget https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/ubuntu2004/x86_64/cuda-ubuntu2004.pin
sudo mv cuda-ubuntu2004.pin /etc/apt/preferences.d/cuda-repository-pin-600

# 2. 添加仓库
sudo apt-key adv --fetch-keys https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/ubuntu2004/x86_64/3bf863cc.pub
sudo add-apt-repository "deb https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/ubuntu2004/x86_64/ /"

# 3. 安装
sudo apt-get update
sudo apt-get -y install cuda-toolkit-12-8
```

## 验证安装

```bash
# 检查nvcc
nvcc --version

# 检查CUDA路径
echo $CUDA_HOME
ls /usr/local/cuda*

# 测试CUDA
cd /usr/local/cuda/samples/1_Utilities/deviceQuery
sudo make
./deviceQuery
```

## 配置CMake

安装完成后，CMake会自动检测CUDA。如果检测不到，可以手动指定：

```bash
cmake -DCUDAToolkit_ROOT=/usr/local/cuda-12.8 ..
```

或者在CMakeLists.txt中设置：

```cmake
set(CUDAToolkit_ROOT "/usr/local/cuda-12.8" CACHE PATH "")
```

## 常见问题

### 1. nvcc: command not found

**解决**：检查PATH环境变量
```bash
export PATH=/usr/local/cuda-12.8/bin:$PATH
```

### 2. CMake找不到CUDA

**解决**：设置CUDAToolkit_ROOT
```bash
cmake -DCUDAToolkit_ROOT=/usr/local/cuda-12.8 ..
```

### 3. 版本不匹配

**解决**：确保CUDA版本与驱动兼容
- 驱动570.181支持CUDA 12.8
- 检查：https://docs.nvidia.com/cuda/cuda-toolkit-release-notes/

## 参考链接

- CUDA官方文档: https://docs.nvidia.com/cuda/
- 驱动兼容性: https://docs.nvidia.com/cuda/cuda-toolkit-release-notes/
- 清华镜像: https://mirrors.tuna.tsinghua.edu.cn/nvidia-cuda/

