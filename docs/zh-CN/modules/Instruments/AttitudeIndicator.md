# 姿态仪（Attitude Indicator）

头文件：`SourceCode/include/Instruments/AttitudeIndicator.h`

## 函数
- `void drawAT(int x0, int y0, float r, float pitch, float roll)`
- `void screwAtI(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`

## 使用示例
```cpp
#include "AttitudeIndicator.h"

int cx = 400, cy = 400; float r = 150.0f;
float pitchDeg = 5.0f; float rollDeg = -10.0f;
drawAT(cx, cy, r, pitchDeg, rollDeg);
```