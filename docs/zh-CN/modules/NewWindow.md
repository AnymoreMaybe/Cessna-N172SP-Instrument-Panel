# 新窗口（newWindow）

头文件：`SourceCode/include/NewWindow/newWindow.h`

## 函数
- `void newWindow(double x, double y, int current_offset_x, int current_offset_y, float offsetX, float offsetY, float total_scale)`

在逻辑坐标 `(x, y)` 处，以给定偏移与缩放因子打开并渲染一个子面板窗口。通常在绘制线程中调用。

## 使用示例
```cpp
#include "newWindow.h"

// 在绘制线程中
double logicalX = 100.0, logicalY = 100.0;
int current_offset_x = 0, current_offset_y = 0;
float offsetX = 0.0f, offsetY = 0.0f, total_scale = 1.0f;
newWindow(logicalX, logicalY, current_offset_x, current_offset_y, offsetX, offsetY, total_scale);
```