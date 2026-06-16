# OpenCV_Camera

基于 OpenCV 的摄像头应用，支持实时预览、截图和录像功能。

## 功能特性

- **实时预览**: 显示摄像头实时画面
- **截图功能**: 按 S 键保存当前帧到 images 目录
- **录像功能**: 按 R 键开始/停止录像，保存到 videos 目录
- **录制指示**: 录像时画面左上角显示红色 "REC" 标识

## 运行环境要求

### 操作系统
- Windows 10/11 (64位)
- Ubuntu 18.04+/CentOS 7+
- macOS 10.14+

### 依赖项

| 依赖 | 版本要求 | 说明 |
|------|----------|------|
| OpenCV | 4.0+ | 核心图像处理库 |
| CMake | 3.10+ | 构建工具 |
| GCC/MSVC | 支持 C++11 | 编译器 |

## 安装依赖

### Windows

1. 下载 OpenCV Windows 版本: https://opencv.org/releases/
2. 解压到本地目录，如 `D:\opencv`
3. 设置环境变量 `OpenCV_DIR` 指向 `build\x64\vc16` 目录

### Ubuntu/Debian

```bash
sudo apt-get update
sudo apt-get install libopencv-dev cmake g++
```

### macOS

```bash
brew install opencv cmake
```

## 编译步骤

### Windows (使用 Visual Studio)

```cmd
mkdir build
cd build
cmake -G "Visual Studio 16 2019" -A x64 ..
cmake --build . --config Release
```

### Linux/macOS

```bash
mkdir build
cd build
cmake ..
make -j4
```

## 运行程序

```bash
# 在项目根目录运行
./build/camera    # Linux/macOS
.\build\Release\camera.exe    # Windows
```

## 快捷键说明

| 按键 | 功能 |
|------|------|
| S | 截图保存到 images/screenshot_*.jpg |
| R | 开始/停止录像，保存到 videos/video_*.avi |
| ESC | 退出程序 |

## 项目结构

```
OpenCV_Camera/
├── src/
│   └── camera.c          # 主程序源码
├── images/               # 截图保存目录
├── videos/               # 录像保存目录
├── build/                # 构建输出目录（自动生成）
├── CMakeLists.txt        # CMake 构建配置
├── README.md             # 项目说明文档
└── .gitignore            # Git 忽略配置
```

## 代码说明

### 主函数流程

1. **初始化摄像头**: 使用 `VideoCapture` 打开默认摄像头 (ID=0)
2. **主循环**: 持续读取帧并显示
3. **按键处理**: 
   - S 键: 使用 `imwrite` 保存当前帧
   - R 键: 使用 `VideoWriter` 创建/释放录像文件
   - ESC: 退出程序
4. **资源释放**: 释放摄像头和录像资源，关闭窗口

### 核心API

| API | 功能 |
|-----|------|
| `VideoCapture` | 摄像头捕获类 |
| `VideoWriter` | 视频写入类 |
| `imshow` | 显示图像窗口 |
| `imwrite` | 保存图像到文件 |
| `waitKey` | 等待按键输入 |

## 常见问题

**Q: 无法打开摄像头？**
- 确保摄像头未被其他程序占用
- 检查摄像头权限（Linux/macOS）
- 尝试更换摄像头设备ID（修改 `cap(0)` 中的数字）

**Q: 编译找不到 OpenCV？**
- 设置 `OpenCV_DIR` 环境变量
- 或在 CMake 命令中指定：`cmake -DOpenCV_DIR=/path/to/opencv ..`

**Q: 截图/录像保存失败？**
- 确保 images/ 和 videos/ 目录存在
- 检查目录写入权限