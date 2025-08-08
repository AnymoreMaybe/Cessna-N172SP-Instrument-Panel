# VOR2 / 下滑道指示仪（Glideslope）

头文件：`SourceCode/include/Others/VOR2.h`

## 函数
- `void drawVOR2(double x0, double y0, double r, double angle, int VOR2DR)`
- `void drawVOR2N(double width, double height, double radius)`
- `void drawVOR2F(double width, double height, double radius)`
- `void drawVOR2T(double width, double height, double radius)`
- `void drawVOR1Line1(double width, double height, double radius, double dot)`
- `void screwGSI(double DIAL_RADIUS, double CENTER_X, double CENTER_Y)`

## 使用示例
```cpp
#include "VOR2.h"

double cx = 800, cy = 1400, r = 120;
double gsAngle = 3.0; // 参考/下滑道角度
int gsFlag = 1;        // 可用标志（示例）

drawVOR2(cx, cy, r, gsAngle, gsFlag);
```