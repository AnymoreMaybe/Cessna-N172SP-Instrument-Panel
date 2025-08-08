# VOR1 / ILS Receiver (CDI)

Header: `SourceCode/include/Others/VOR1.h`

## Functions
- `void drawVOR1(double x0, double y0, double r, double angle, int VOR1DR, double vdf)`
- `void drawVOR1N(double width, double height, double radius)`
- `void drawVOR1F(double width, double height, double radius)`
- `void drawVOR1T(double width, double height, double radius)`
- `void drawLine1(double width, double height, double radius, double dot)`
- `void drawLine2(double width, double height, double radius, double dot2)`
- `void screwCDI(double DIAL_RADIUS, double CENTER_X, double CENTER_Y)`

## Usage Example
```cpp
#include "VOR1.h"

double cx = 400, cy = 1400, r = 120;
double obsAngle = 180.0; // OBS/course
int toFromFlag = 1;       // 1=TO, 0=OFF, -1=FROM (example mapping)
double deflection = -2.0; // dots left (-) / right (+)

drawVOR1(cx, cy, r, obsAngle, toFromFlag, deflection);
```