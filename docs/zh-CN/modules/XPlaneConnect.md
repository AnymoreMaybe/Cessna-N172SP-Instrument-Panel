# X‑Plane Connect（XPC）API（项目用到的子集）

头文件：`SourceCode/include/xplaneConnect/xplaneConnect.h`

本项目通过 X‑Plane Connect 的 C API 使用 UDP 与 X‑Plane 通讯。

## 套接字
- `XPCSocket openUDP(const char* xpIP)`：连接到运行 X‑Plane 的主机。
- `void closeUDP(XPCSocket sock)`：关闭连接。

## DataRef 与数据
- `int readDATA(XPCSocket sock, float data[][9], int rows)` / `int sendDATA(...)`
- `int getDREF(XPCSocket sock, const char* dref, float values[], int* size)`
- `int sendDREF(XPCSocket sock, const char* dref, float values[], int size)`

## 位置与操纵面
- `int getPOSI(XPCSocket sock, double values[7], char ac)` / `int sendPOSI(...)`
- `int getCTRL(XPCSocket sock, float values[7], char ac)` / `int sendCTRL(...)`

## 示例：打开连接并读取位置
```cpp
#include "xplaneConnect.h"

const char* ip = MYIP; // 配置见 Thread.h
XPCSocket sock = openUDP(ip);

double posi[7] = {0};
getPOSI(sock, posi, 0);
// posi = [Lat, Lon, Alt, Pitch, Roll, Yaw, Gear]

closeUDP(sock);
```