# Vacuum Pressure & Battery Ammeter

Header: `SourceCode/include/Others/VacuumBattery.h`

## Functions
- `void drawVBT(double circle_x, double circle_y, double circle_r, double angle, double angle2)`
- `void g2(double circle_x, double circle_y, double circle_r)`
- `void drawScale1(double circle_x, double circle_y, double circle_r)`
- `void drawScale2(double circle_x, double circle_y, double circle_r)`
- `void leftzhizhen(double circle_x, double circle_y, double circle_r, double angle)`
- `void rightzhizhen(double circle_x, double circle_y, double circle_r, double angle)`
- `void cover(double circle_x, double circle_y, double circle_r)`
- `void screwcVBT(double centerX, double centerY, double dialRadius)`

## Usage Example
```cpp
#include "VacuumBattery.h"

double cx = 1200, cy = 1400, r = 120;
double vacuumAngle = 0.5; // normalized angle
double ampAngle = -0.2;

drawVBT(cx, cy, r, vacuumAngle, ampAngle);
```