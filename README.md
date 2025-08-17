# 视频播放器项目

## 项目概述
该项目实现了一个运行在 ARM Linux 平台上的简易视频播放器。程序使用 `mplayer` 作为后端，通过 LCD 屏幕显示视频并响应触摸屏输入，支持进度条和音量条的实时更新。

## 目录结构
- `src/`：核心源代码，包括主程序、LCD 绘图、线程处理等模块。
- `include/`：头文件目录。
- `lib/`：预编译的第三方库，如 `libjpeg` 和 `freetype`。
- `material/`：界面素材图片。
- `data/`：字体等数据文件。

## 编译与运行
项目默认使用交叉编译器 `arm-linux-gnueabihf-gcc`，并依赖 `libjpeg` 与 `freetype` 库。运行 `make` 将在当前目录生成可执行文件 `app`：

```bash
make
```

如需清理生成文件，可执行：

```bash
make clean
```

## 核心模块
### 主程序 `main.c`
- 初始化互斥量、条件变量以及触摸屏信号量。
- 遍历指定目录，构建视频和 JPEG 文件链表。
- 打开 LCD 设备并在右侧显示预览图像。
- 启动播放进程以及三个线程：获取触屏指令、向 `mplayer` 写命令、读取视频信息。

### 线程处理 `pthread.c`
- `get_main_instrcution`：读取触摸屏输入并通过信号量通知主线程。
- `write_command`：周期性向 `mplayer` 写入控制命令（如获取播放进度和时长）。
- `get_video_info`：从管道读取 `mplayer` 输出，解析播放进度并更新界面。

### LCD 操作 `lcd.c`
提供一系列绘图函数，用于清屏、重绘进度条与音量条等，现已引入双缓冲与通用矩形/进度条绘制 API，减少闪烁并简化代码。

## 最近更新
- 新增 `theme.h` 统一管理界面颜色常量。
- `lcd.c` 引入双缓冲机制并封装 `fill_rect`、`draw_progress_bar` 等通用函数。

## 运行环境建议
- ARM Linux 开发板，需支持触摸屏和 LCD 显示。
- 安装 `mplayer`、`libjpeg`、`freetype` 等依赖库。

