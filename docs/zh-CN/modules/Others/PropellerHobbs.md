# 螺旋桨转速与霍布斯计（Propeller RPM & Hobbs）

头文件：`SourceCode/include/Others/PropellerHobbs.h`

## 函数
- `void drawPHI(int x0, int y0, int r0, double engineRPM)`
- `void draw_frameworkPHI()`
- `void draw_pointerPHI(double radin)`
- `void draw_kuangPHI()`
- `void screwPHI()`
- `void numberPanelPHI()`

## 使用示例
```cpp
#include "PropellerHobbs.h"

int cx = 1600, cy = 1400, r = 120;
double rpm = 2350.0;
drawPHI(cx, cy, r, rpm);
```