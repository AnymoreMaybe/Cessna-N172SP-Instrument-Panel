# X-Plane Connect (XPC) API

Public header: `SourceCode/include/xplaneConnect/xplaneConnect.h`

This project uses the X-Plane Connect C API for UDP communication with X-Plane.

## Sockets
- `XPCSocket openUDP(const char* xpIP)`: open connection to host running X-Plane.
- `void closeUDP(XPCSocket sock)`: close connection.

## DataRefs and Data
- `int readDATA(XPCSocket sock, float data[][9], int rows)` / `int sendDATA(...)`
- `int getDREF(XPCSocket sock, const char* dref, float values[], int* size)`
- `int sendDREF(XPCSocket sock, const char* dref, float values[], int size)`

## Position & Controls
- `int getPOSI(XPCSocket sock, double values[7], char ac)` / `int sendPOSI(...)`
- `int getCTRL(XPCSocket sock, float values[7], char ac)` / `int sendCTRL(...)`

## Example: Open socket and read position
```cpp
#include "xplaneConnect.h"

const char* ip = MYIP; // configured in Thread.h
XPCSocket sock = openUDP(ip);

double posi[7] = {0};
getPOSI(sock, posi, 0);
// posi = [Lat, Lon, Alt, Pitch, Roll, Yaw, Gear]

closeUDP(sock);
```