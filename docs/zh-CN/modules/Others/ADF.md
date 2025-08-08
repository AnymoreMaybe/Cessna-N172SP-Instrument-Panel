# ADF（自动定向仪）

头文件：`SourceCode/include/Others/ADF.h`

## 函数
- `void drawADF(double x0, double y0, double r, double angle)`
- `void screwADF(double DIAL_RADIUS, double CENTER_X, double CENTER_Y)`

## 使用示例
```cpp
#include "ADF.h"

double cx = 400, cy = 900, r = 120;
double bearingDeg = 275.0; // 指向 NDB 的方位角
drawADF(cx, cy, r, bearingDeg);
```