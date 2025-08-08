# 线程与数据共享

头文件：`SourceCode/include/Thread/Thread.h`

## 类型
- `DashboardData`：全局共享的仪表数据结构。通过 `sharedData` 访问，并用 `sharedData.mtx` 保护并发读写。

主要字段：
- `pitch`, `roll`：姿态角（度）
- `heightAM`：高度（英尺）
- `airspeed`：指示空速（节）
- `verticalSpeed`：垂直速度（英尺/分）
- `turn_rate`, `turn_rate2`：转弯协调仪输入
- `heading`：航向（度）
- `vor1hdef`, `vor2hdef`, `vor1dr`, `vor2dr`, `vor1vdf`：导航偏航/旗标
- `Oilc`, `Oilp`, `I`, `pressure`, `left`, `right`, `engine`, `engineRPM`

## 全局
- `extern DashboardData sharedData`

## 函数
- `void xplaneDataThread()`：通过 UDP（见 `xplaneConnect.h`）从 X‑Plane 拉取数据并更新 `sharedData`。
- `void drawingThread(int width, int height, PIMAGE homepage, float scale, int offset_x, int offset_y)`：使用 `sharedData` 持续绘制仪表到屏幕，`homepage` 为预渲染的底图。

## 使用示例
```cpp
#include "Thread.h"

int main() {
  // 准备主页底图（参见 HomePage 模块）
  PIMAGE homepage = newimage(2560, 1600);
  settarget(homepage);
  drawHomePage(2560, 1600);
  settarget(nullptr);

  std::thread t1(xplaneDataThread);
  std::thread t2(drawingThread, getwidth(), getheight(), homepage, 1.0f, 0, 0);

  t1.join();
  t2.join();
}
```