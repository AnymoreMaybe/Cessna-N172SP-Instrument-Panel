# Chronometer

Header: `SourceCode/include/Others/Chronometer.h`

## Functions
- `void drawCNM(float CENTER_X_BASE, float CENTER_Y_BASE, float DIAL_RADIUS_BASE)`
- `void get_time(int* h, int* m, int* s)`
- `double updateinput1(double current_heading)`
- `void outerCircle1(double centerX, double centerY, double dialRadius)`
- `void drawnumbers(double centerX, double centerY, double dialRadius)`
- `void shadow(double centerX, double centerY, double dialRadius)`
- `void anniu(double centerX, double centerY, double dialRadius)`
- `void drawrectangle(double centerX, double centerY, double dialRadius)`
- `void draw_digit(float scale, int x, int y, int num, int color)`

## Usage Example
```cpp
#include "Chronometer.h"

float cx = 800, cy = 900, r = 120;
drawCNM(cx, cy, r);
```