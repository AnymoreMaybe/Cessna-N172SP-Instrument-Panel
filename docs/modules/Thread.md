# Threads and Data Sharing

Public header: `SourceCode/include/Thread/Thread.h`

## Types
- `DashboardData`: global shared structure holding instrument values. Access with `sharedData` guarded by `sharedData.mtx`.

Key fields:
- `pitch`, `roll`: aircraft attitude (degrees)
- `heightAM`: altitude (feet)
- `airspeed`: KIAS
- `verticalSpeed`: fpm
- `turn_rate`, `turn_rate2`: turn coordinator inputs
- `heading`: degrees magnetic
- `vor1hdef`, `vor2hdef`, `vor1dr`, `vor2dr`, `vor1vdf`: nav indicators
- `Oilc`, `Oilp`, `I`, `pressure`, `left`, `right`, `engine`, `engineRPM`

## Globals
- `extern DashboardData sharedData`

## Functions
- `void xplaneDataThread()`: Fetches data from X-Plane via UDP (see `xplaneConnect.h`) and updates `sharedData`.
- `void drawingThread(int width, int height, PIMAGE homepage, float scale, int offset_x, int offset_y)`: Renders instruments to the screen using `sharedData` and a pre-rendered homepage image.

## Usage Example
```cpp
#include "Thread.h"

int main() {
  // Prepare a pre-rendered homepage image (see HomePage module)
  PIMAGE homepage = newimage(2560, 1600);
  settarget(homepage);
  drawHomePage(2560, 1600);
  settarget(nullptr);

  std::thread t1(xplaneDataThread);
  std::thread t2(drawingThread, getwidth(), getheight(), homepage, 1.0f, 0, 0);

  t1.join();
  t2.join();
}
```