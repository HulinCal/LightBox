# LightBox

一个基于Qt开发的多功能多媒体工具箱应用程序。
软件就界面：
![软件界面](https://github.com/HulinCal/LightBox/blob/main/images/screen.png?raw=true){target="_blank"}

## 功能特性

### 视频工具
- **屏幕录制** - 支持区域选择、音频录制、视频编码
- **视频转GIF** - 将视频文件转换为GIF动图
- **视频剪切** - 精确剪辑视频片段
- **视频去水印** - 移除视频中的水印
- **视频加水印** - 为视频添加水印
- **视频截图** - 从视频中截取高质量图片

### 图片工具
- **图片去水印** - 移除图片中的水印

### 其他功能
- 内置百度网页视图
- 工具箱导航栏
- 快捷键支持

## 技术栈

- **框架**: Qt 5.15.2
- **语言**: C++17
- **编译器**: MSVC 2019
- **图像处理**: OpenCV 4.5.5
- **视频处理**: FFmpeg 7.1.1
- **Qt模块**: Core, GUI, Multimedia, MultimediaWidgets, Network, WebEngineWidgets

## 项目结构

```
LightBox/
├── pages/              # 功能页面
│   ├── screenrecord/   # 屏幕录制模块
│   ├── addvideowatermark.cpp    # 视频加水印
│   ├── removevideowatermark.cpp # 视频去水印
│   ├── videocut.cpp             # 视频剪切
│   ├── video2gif.cpp            # 视频转GIF
│   ├── videosnapshot.cpp        # 视频截图
│   └── removephotowatermask.cpp # 图片去水印
├── player/             # 播放器相关
├── drawscreen.*        # 屏幕绘制
├── mainwindow.*        # 主窗口
└── LightBox.pro        # 项目配置
```

## 编译说明

### 依赖
- Qt 5.15.2 或更高版本
- OpenCV 4.5.5
- FFmpeg 7.1.1

### 编译步骤

1. 确保已正确配置Qt开发环境
2. 配置OpenCV和FFmpeg库路径（见LightBox.pro）
3. 使用Qt Creator打开LightBox.pro
4. 选择构建配置（Debug/Release）
5. 构建并运行

## 系统要求

- Windows 10/11
- 支持 Qt 5.15.2 的硬件配置

## License

本项目仅供学习和个人使用。
