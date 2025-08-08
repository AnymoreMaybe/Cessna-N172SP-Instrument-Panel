# Airspeed Indicator

Header: `SourceCode/include/Instruments/AirspeedIndicator.h`

## Functions
- `void drawAI(int x0, int y0, int r0, double speed)`
- `void draw_framework()`
- `void draw_pointer(double radin)`
- `void draw_kuang()`
- `void screwAI()`

Typical callers use `drawAI`, which composes the full instrument. Helper functions draw sub-elements.

## Usage Example
```cpp
#include "AirspeedIndicator.h"

int centerX = 400, centerY = 400, radius = 150;
double kias = 90.0; // knots indicated airspeed
drawAI(centerX, centerY, radius, kias);
```