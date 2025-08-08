# Turn Coordinator

Header: `SourceCode/include/Instruments/TurnCoordinator.h`

## Functions
- `void drawTC(double x0, double y0, double r, double turn_rate, double turn_rate2)`
- `void g(double circle_x, double circle_y, double circle_r)`
- `void rightrevolve(double circle_x, double circle_y, double circle_r, double angle)`
- `void rightellipse(double circle_x, double circle_y, double circle_r, double angle1)`
- `void screwTC(double centerX, double centerY, double dialRadius)`

## Usage Example
```cpp
#include "TurnCoordinator.h"

double cx = 1600, cy = 400, r = 150;
double turnRate = 0.5; // normalized
double slipSkid = -0.2; // normalized

drawTC(cx, cy, r, turnRate, slipSkid);
```