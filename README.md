# sclInspector - 工业级3D计量与检测软件

本项目是一款对标 PolyWorks/GOM Inspect 的专业 3D 测量软件。核心能力包括 CAD（STEP/IGES）解析、海量点云处理、精密配准及 3D 误差色谱分析。

## 技术栈

- **C++17** - 核心开发语言
- **Qt 6** - UI框架
- **OpenCASCADE (OCCT)** - CAD几何处理
- **PCL** - 点云处理
- **VTK** - 3D可视化
- **Eigen3** - 数学计算

## 系统要求

- **操作系统**: Ubuntu 24.04 LTS
- **内存**: 建议 16GB 以上
- **磁盘空间**: 建议 30GB 以上（编译OpenCASCADE需要大量空间）
- **显卡**: 支持 OpenGL 4.0+ 的独立显卡（用于流畅的3D渲染）

## 依赖安装

### 1. 更新系统并安装基础工具

```bash
sudo apt-get update
sudo apt-get upgrade
sudo apt-get install build-essential cmake git
```

### 2. 安装Qt 6

```bash
sudo apt-get install qt6-base-dev qt6-tools-dev libqt6opengl6-dev

# 如需OpenGL支持，安装以下包
sudo apt-get install libgl1-mesa-dev libglu1-mesa-dev
```

### 3. 安装Eigen3

```bash
sudo apt-get install libeigen3-dev
```

### 4. 安装PCL (Point Cloud Library)

```bash
sudo apt-get install libpcl-dev
```

### 5. 安装VTK

```bash
sudo apt-get install libvtk9-dev libvtk9-qt-dev
```

**注意：** 必须安装 `-dev` 包才能进行开发，否则无法找到头文件和 pkg-config 配置。

### 6. 安装OpenCASCADE

Ubuntu 24.04 官方源中没有预编译的 OpenCASCADE，需要从源码编译：

```bash
# 安装OpenCASCADE依赖
sudo apt-get install libfreetype-dev=2.11.1+dfsg-1build1 libfreetype6=2.11.1+dfsg-1build1 libfreetype6-dev=2.11.1+dfsg-1build1

# 克隆OpenCASCADE源码
git clone --depth 1 --branch V7_8_0 https://github.com/Open-Cascade-SAS/OCCT.git
cd OCCT

# 配置编译
mkdir build && cd build
cmake .. \
    -DBUILD_MODULE_Draw=OFF \
    -DBUILD_MODULE_Visualization=OFF \
    -DBUILD_MODULE_OSD=OFF \
    -DBUILD_MODULE_DataExchange=ON \
    -DBUILD_MODULE_BRepAlgo=ON \
    -DBUILD_MODULE_Geom=ON \
    -DBUILD_MODULE_GeomLite=OFF \
    -DBUILD_MODULE_Mesh=ON \
    -DBUILD_MODULE_ShapeFix=ON \
    -DBUILD_MODULE_StdPrs=ON \
    -DBUILD_MODULE_TopAlgo=ON \
    -DBUILD_MODULE_StlTransfer=ON \
    -DBUILD_MODULE_XSStorage=ON \
    -DBUILD_SAMPLES=OFF \
    -DBUILD_TESTS=OFF \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_PREFIX_PATH=/usr \
    -DUSE_VTK=OFF \
    -DUSE_FREETYPE=OFF

# 编译
make -j$(nproc)

# 安装
sudo make install
sudo ldconfig
```

## 验证安装

安装完成后，可使用以下命令验证各库是否正确安装：

```bash
# 检查Qt6 (注意：Ubuntu 24.04 需要使用完整路径)
/usr/lib/qt6/bin/qmake --version
# 或添加到PATH: export PATH=/usr/lib/qt6/bin:$PATH

# 检查Eigen3
pkg-config --modversion eigen3

# 检查PCL (需要安装 libpcl-dev)
pkg-config --modversion pcl

# 检查VTK (需要安装 libvtk9-dev)
pkg-config --modversion vtk9.1

# 检查OpenCASCADE (如果编译安装)
ls /usr/local/lib/libTK*
```

## 编译项目

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
```

## 常见问题

### Q: Qt6包依赖冲突
A: Ubuntu 24.04 官方源的Qt6包存在版本冲突。请只安装 `qt6-base-dev` 和 `qt6-tools-dev`，OpenGL支持通过 `libgl1-mesa-dev` 获取。

### Q: 编译PCL时找不到Qt6
A: 确保已安装 `qt6-base-dev`

### Q: OpenCASCADE编译失败
A: 确保所有依赖已安装，特别是 `libtbb-dev` 和 OpenGL开发库

### Q: VTK不支持Qt6
A: Ubuntu 24.04的VTK 9可能不完全支持Qt6，如遇问题建议从源码编译VTK并启用Qt6支持

## 相关文档

- [软件设计说明书](./软件设计.md)
