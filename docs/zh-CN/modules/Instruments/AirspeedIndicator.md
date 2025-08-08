# 空速表（Airspeed Indicator）

头文件：`SourceCode/include/Instruments/AirspeedIndicator.h`

## 函数
- `void drawAI(int x0, int y0, int r0, double speed)`
- `void draw_framework()`
- `void draw_pointer(double radin)`
- `void draw_kuang()`
- `void screwAI()`

常用调用为 `drawAI`，其余为子元素绘制辅助函数。

## 使用示例
```cpp
#include "AirspeedIndicator.h"

int centerX = 400, centerY = 400, radius = 150;
double kias = 90.0; // 节
drawAI(centerX, centerY, radius, kias);
```