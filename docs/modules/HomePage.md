# Home Page

Public header: `SourceCode/include/HomePage/HomePage.h`

## Functions
- `void drawHomePage(float width, float height)`: Draws the static instrument panel layout onto the current EGE target image of the specified size.
- `void bigshadow(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void smallscrew(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void shadowHomepage(float CENTER_X, float CENTER_Y, float DIAL_RADIUS)`
- `void bkshapeHomepage(float x, float y, float h)`
- `void numberHomepage(float x, float y, float h)`
- `void buttonHomepage(float x, float y, float h, float button_x)`
- `void drawPanle(float x, float y, float h)`

These helpers render decorative elements of the panel. Most callers only need `drawHomePage`.

## Usage Example
```cpp
#include <graphics.h>
#include "HomePage.h"

const float base_width = 2560.0f;
const float base_height = 1600.0f;
PIMAGE homepage = newimage(base_width, base_height);
settarget(homepage);
drawHomePage(base_width, base_height);
settarget(nullptr);
```