# 高度表（Altimeter）

头文件：`SourceCode/include/Instruments/Altimeter.h`

## 函数
- `void drawAM(float x, float y, float r, float height)`
- `void drawScaleAndNumbers(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void drawInnerScaleAndNumbers(double current_heading, float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void drawInnerScaleAndNumbers2(double current_heading, float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void innercircle(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void lineN(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void outerCircle(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void drawButton(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void shadowAM(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void fillpie2(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void fillpie1(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `float heightToAngle(float height)`
- `float heightToAngle2(float height)`
- `float heightToAngle3(float height)`
- `void ten_thousand(float height, float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void thousand(float height, float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void hundred(float height, float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `double updateheadingAM(double current_heading)`

常用调用为 `drawAM`。

## 使用示例
```cpp
#include "Altimeter.h"

float cx = 800, cy = 400, r = 150;
float altitudeFeet = 4500.0f;
drawAM(cx, cy, r, altitudeFeet);
```