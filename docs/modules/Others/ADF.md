# ADF (Automatic Direction Finder)

Header: `SourceCode/include/Others/ADF.h`

## Functions
- `void drawADF(double x0, double y0, double r, double angle)`
- `void screwADF(double DIAL_RADIUS, double CENTER_X, double CENTER_Y)`

## Usage Example
```cpp
#include "ADF.h"

double cx = 400, cy = 900, r = 120;
double bearingDeg = 275.0;
drawADF(cx, cy, r, bearingDeg);
```