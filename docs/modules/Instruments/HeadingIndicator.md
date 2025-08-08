# Heading Indicator

Header: `SourceCode/include/Instruments/HeadingIndicator.h`

## Functions
- `void drawHI(double x0, double y0, double radius, double current_heading)`
- `void pointOrange(double width, double height, double radius)`
- `void pointPlane(double width, double height, double radius)`
- `void scale(double width, double height, double radius, double current_heading)`
- `void dialFrame(double width, double height, double radius)`
- `void buttonhi(double width, double height, double radius)`
- `void specialPointOrange(double width, double height, double radius, double angle)`
- `void screw(double DIAL_RADIUS, double CENTER_X, double CENTER_Y)`

Typical callers use `drawHI`.

## Usage Example
```cpp
#include "HeadingIndicator.h"

double cx = 1200, cy = 400, r = 150;
double headingDeg = 123.0;
drawHI(cx, cy, r, headingDeg);
```