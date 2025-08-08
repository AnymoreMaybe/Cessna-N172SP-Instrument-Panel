# N172SP 文档（中文）

## 概述
N172SP 是一个 Cessna 172 SP 机械仪表板渲染程序，通过 X-Plane Connect 实时获取飞行数据。应用会打开无边框全屏窗口，初始化仪表板 UI，并启动线程持续获取数据与绘制界面。

- 入口：`SourceCode/src/Main/main.cpp`
- 线程：`xplaneDataThread`、`drawingThread`（声明于 `SourceCode/include/Thread/Thread.h`）
- 公共仪表 API 声明在 `SourceCode/include/...` 下的各头文件

## 快速开始
1. 确保 X-Plane 已运行，并启用 X-Plane Connect 插件；`Thread.h` 中的 `MYIP` 为 X‑Plane 所在主机 IP。
2. 使用 Visual Studio 构建解决方案 `N172SP.sln`（x64 或 Win32），项目使用 C++17。
3. 运行可执行文件，程序会：
   - 读取显示器物理分辨率，创建无边框全屏窗口；
   - 用 `drawHomePage()` 绘制静态面板底图；
   - 启动 `xplaneDataThread()` 获取实时飞行数据；
   - 启动 `drawingThread()` 按共享数据绘制仪表。

## 运行时数据流
- `xplaneDataThread()` 通过 UDP（`xplaneConnect.h`）与 X‑Plane 通讯，更新全局 `sharedData`（见 `Thread.h` 中 `DashboardData`）。
- `drawingThread()` 读取 `sharedData`，调用各仪表的绘制函数（如 `drawAT`、`drawAM`、`drawHI` 等）。

## 模块导航
- 主页面与窗口：`docs/zh-CN/modules/HomePage.md`、`docs/zh-CN/modules/NewWindow.md`
- 线程与数据：`docs/zh-CN/modules/Thread.md`
- 仪表组件：`docs/zh-CN/modules/Instruments/*.md`
- 其他组件：`docs/zh-CN/modules/Others/*.md`
- X‑Plane Connect（项目用到的子集）：`docs/zh-CN/modules/XPlaneConnect.md`

## 代码示例
节选自 `main.cpp`：

```cpp
// 初始化窗口与主页底图
setcaption("N172SP");
initgraph(-1, -1, INIT_NOFORCEEXIT | INIT_NOBORDER);
PIMAGE temp_homepage = newimage(2560, 1600);
settarget(temp_homepage);
drawHomePage(2560, 1600);
settarget(nullptr);

// 启动线程
std::thread dataThread(xplaneDataThread);
std::thread drawThread(drawingThread, width, height, homepage, scale, offset_x, offset_y);

dataThread.join();
drawThread.join();
```