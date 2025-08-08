# 垂直速度表（Vertical Speed Indicator）

头文件：`SourceCode/include/Instruments/VerticalSpeedIndicator.h`

## 函数
- `void drawVS(int x0, int y0, int r0, double VerticalSpeed)`
- `void draw_kuangVS()`
- `void draw_frameworkVS()`
- `void draw_pointerVS(double radin)`
- `void draw_bkVS()`
- `void VSscrew(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`

## 使用示例
```cpp
#include "VerticalSpeedIndicator.h"

int cx = 2000, cy = 400, r = 150;
double fpm = -700.0;
drawVS(cx, cy, r, fpm);
```