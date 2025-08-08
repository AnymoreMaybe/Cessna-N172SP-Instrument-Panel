# Oil Temperature & Pressure

Header: `SourceCode/include/Others/TempPress.h`

## Functions
- `void drawOTP(double circle_x, double circle_y, double circle_r, double angle, double angle2)`
- `void g3(double circle_x, double circle_y, double circle_r)`
- `void drawScale3(double circle_x, double circle_y, double circle_r)`
- `void drawScale4(double circle_x, double circle_y, double circle_r)`
- `void leftzhizhen1(double circle_x, double circle_y, double circle_r, double angle)`
- `void rightzhizhen1(double circle_x, double circle_y, double circle_r, double angle)`
- `void cover2(double circle_x, double circle_y, double circle_r)`
- `void screwc(double centerX, double centerY, double dialRadius)`

## Usage Example
```cpp
#include "TempPress.h"

double cx = 2000, cy = 900, r = 120;
double oilTempAngle = 0.3; // normalized angle
double oilPressAngle = 0.6;

drawOTP(cx, cy, r, oilTempAngle, oilPressAngle);
```