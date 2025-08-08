# Fuel Quantity Indicator

Header: `SourceCode/include/Others/Fuel.h`

## Functions
- `void drawFUI(double centerX, double centerY, double dialRadius, double left, double right)`
- `double updateinputFQI(double current_heading)`
- `void screwFQI(double centerX, double centerY, double dialRadius)`
- `void innerCircleFQI1(double centerX, double centerY, double dialRadius)`
- `void outerCircleFQI1(double CENTER_X, double CENTER_Y, double DIAL_RADIUS)`
- `void drawScaleFQI1(double centerX, double centerY, double dialRadius)`
- `void drawScaleFQI2(double centerX, double centerY, double dialRadius)`
- `void drawnumbersFQI(double centerX, double centerY, double dialRadius)`
- `void buttonFQI(double centerX, double centerY, double dialRadius)`
- `void leftheadFQI(double current_heading, double centerX, double centerY, double dialRadius, double left)`
- `void rightheadFQI(double current_heading, double centerX, double centerY, double dialRadius, double right)`

## Usage Example
```cpp
#include "Fuel.h"

double cx = 1200, cy = 900, r = 120;
double leftGal = 12.5, rightGal = 13.0;
drawFUI(cx, cy, r, leftGal, rightGal);
```