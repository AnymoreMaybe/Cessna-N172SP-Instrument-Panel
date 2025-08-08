# Attitude Indicator

Header: `SourceCode/include/Instruments/AttitudeIndicator.h`

## Functions
- `void drawAT(int x0, int y0, float r, float pitch, float roll)`
- `void screwAtI(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`

## Usage Example
```cpp
#include "AttitudeIndicator.h"

int cx = 400, cy = 400; float r = 150.0f;
float pitchDeg = 5.0f; float rollDeg = -10.0f;
drawAT(cx, cy, r, pitchDeg, rollDeg);
```