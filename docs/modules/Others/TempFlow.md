# Exhaust Gas Temperature & Fuel Flow

Header: `SourceCode/include/Others/TempFlow.h`

## Functions
- `void drawTFF(double centerX, double centerY, double dialRadius, double engine)`
- `double updateinputFFI(double current_heading)`
- `void screwFFI(double centerX, double centerY, double dialRadius)`
- `void innerCircleFFI(double centerX, double centerY, double dialRadius)`
- `void outerCircleFFI(double CENTER_X, double CENTER_Y, double DIAL_RADIUS)`
- `void drawScaleFFI1(double centerX, double centerY, double dialRadius)`
- `void drawScaleFFI2(double centerX, double centerY, double dialRadius)`
- `void drawnumbersFFI(double centerX, double centerY, double dialRadius)`
- `void anniuFFI(double centerX, double centerY, double dialRadius)`
- `void buttonFFI(double centerX, double centerY, double dialRadius)`
- `void leftheadFFI(double current_heading, double centerX, double centerY, double dialRadius)`
- `void rightheadFFI(double current_heading, double centerX, double centerY, double dialRadius, double engine)`

## Usage Example
```cpp
#include "TempFlow.h"

double cx = 1600, cy = 900, r = 120;
double fuelFlow = 8.2; // gph or normalized

drawTFF(cx, cy, r, fuelFlow);
```