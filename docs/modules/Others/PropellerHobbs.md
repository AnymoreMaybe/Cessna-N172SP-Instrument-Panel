# Propeller RPM & Hobbs Meter

Header: `SourceCode/include/Others/PropellerHobbs.h`

## Functions
- `void drawPHI(int x0, int y0, int r0, double engineRPM)`
- `void draw_frameworkPHI()`
- `void draw_pointerPHI(double radin)`
- `void draw_kuangPHI()`
- `void screwPHI()`
- `void numberPanelPHI()`

## Usage Example
```cpp
#include "PropellerHobbs.h"

int cx = 1600, cy = 1400, r = 120;
double rpm = 2350.0;
drawPHI(cx, cy, r, rpm);
```