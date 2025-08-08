# 主页面（HomePage）

头文件：`SourceCode/include/HomePage/HomePage.h`

## 函数
- `void drawHomePage(float width, float height)`：在当前 EGE 目标图像上按给定尺寸绘制仪表板静态布局。
- `void bigshadow(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void smallscrew(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void shadowHomepage(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void bkshapeHomepage(float x, float y, float h)`
- `void numberHomepage(float x, float y, float h)`
- `void buttonHomepage(float x, float y, float h, float button_x)`
- `void drawPanle(float x, float y, float h)`

以上辅助函数用于绘制装饰元素。通常只需调用 `drawHomePage`。

## 使用示例
```cpp
#include <graphics.h>
#include "HomePage.h"

const float base_width = 2560.0f;
const float base_height = 1600.0f;
PIMAGE homepage = newimage(base_width, base_height);
settarget(homepage);
drawHomePage(base_width, base_height);
settarget(nullptr);
```