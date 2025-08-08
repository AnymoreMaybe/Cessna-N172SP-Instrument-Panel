# New Window

Public header: `SourceCode/include/NewWindow/newWindow.h`

## Function
- `void newWindow(double x, double y, int current_offset_x, int current_offset_y, float offsetX, float offsetY, float total_scale)`

Opens a new instrument panel window at logical position `(x, y)` using the given offsets and scale factors. This is intended to be called from the drawing thread to render a movable/scaled subpanel.

## Usage Example
```cpp
#include "newWindow.h"

// Within drawing thread
double logicalX = 100.0, logicalY = 100.0;
int current_offset_x = 0, current_offset_y = 0;
float offsetX = 0.0f, offsetY = 0.0f, total_scale = 1.0f;
newWindow(logicalX, logicalY, current_offset_x, current_offset_y, offsetX, offsetY, total_scale);
```