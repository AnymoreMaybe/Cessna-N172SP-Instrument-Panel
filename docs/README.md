# N172SP Documentation

## Overview
N172SP is a Cessna 172 SP mechanical instrument panel renderer with live data sourced via X-Plane Connect. The application opens a full-screen borderless window, initializes the instrument panel UI, and spawns threads to fetch flight data from X-Plane and render the panel continuously.

- Entry point: `SourceCode/src/Main/main.cpp`
- Threads: `xplaneDataThread`, `drawingThread` (declared in `SourceCode/include/Thread/Thread.h`)
- Public instrument APIs are declared in headers under `SourceCode/include/...`

## Getting Started
1. Ensure X-Plane is running with the X-Plane Connect plugin enabled and reachable at the IP defined by `MYIP` in `SourceCode/include/Thread/Thread.h`.
2. Build the Visual Studio solution `N172SP.sln` (x64 or Win32). The app targets C++17.
3. Run the executable. On launch, the app:
   - Gets the display’s physical resolution and configures a full-screen borderless window.
   - Creates a homepage image and draws the static panel layout using `drawHomePage()`.
   - Starts `xplaneDataThread()` to fetch live data.
   - Starts `drawingThread()` to render instruments using shared data.

## Runtime Data Flow
- `xplaneDataThread()` communicates with X-Plane via the XPC UDP API (`xplaneConnect.h`) and updates `sharedData` (see `DashboardData` in `Thread.h`).
- `drawingThread()` reads from `sharedData` to call draw functions for each instrument (e.g., `drawAT`, `drawAM`, `drawHI`, etc.).

## Module Guides
- Instruments: `docs/modules/Instruments/*.md`
- Others: `docs/modules/Others/*.md`
- Home and Window: `docs/modules/HomePage.md`, `docs/modules/NewWindow.md`
- Threads and Data: `docs/modules/Thread.md`
- X-Plane Connect API (subset used): `docs/modules/XPlaneConnect.md`

## Examples
See each module page for concise usage snippets. A minimal outline from `main.cpp`:

```cpp
// Initialize window and homepage
setcaption("N172SP");
initgraph(-1, -1, INIT_NOFORCEEXIT | INIT_NOBORDER);
PIMAGE temp_homepage = newimage(2560, 1600);
settarget(temp_homepage);
drawHomePage(2560, 1600);
settarget(nullptr);

// Start threads
std::thread dataThread(xplaneDataThread);
std::thread drawThread(drawingThread, width, height, homepage, scale, offset_x, offset_y);

dataThread.join();
drawThread.join();
```