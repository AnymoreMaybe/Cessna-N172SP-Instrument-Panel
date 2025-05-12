#pragma once
#include <iostream>
#include <thread>
#include <mutex>
#include "xplaneConnect.h" // 保留必要的头文件包含

#ifndef MYIP
#define MYIP "127.0.0.1"
#endif

using namespace std;

//本来是main函数里面要用的
#include <graphics.h>
#include <algorithm> // 用于 std::min

#ifndef M_PI
#define M_PI 3.14159265358979323846

#endif

// 各仪表盘数据类型及共享数据结构体
struct DashboardData {
    std::mutex mtx;          // 互斥锁，用于保护数据访问
    mouse_msg msg;
    float pitch, roll, heightAM, airspeed, verticalSpeed, turn_rate, turn_rate2, heading, vor1hdef, vor2hdef, vor1dr, vor2dr, vor1vdf;
    // 其他仪表盘数据可在此继续添加
    float Oilc, Oilp;//油温油压
    float I, pressure;//电流，压力
    float left, right, engine;//左侧右侧油箱，燃油速度
};

extern DashboardData sharedData;  // 声明全局共享数据

// 数据获取线程函数声明（原 xplaneDataThread）
void xplaneDataThread();

// 绘制线程函数声明（原 drawingThread，参数根据需求保留）
void drawingThread(
    int width,
    int height,
    PIMAGE homepage,
    float scale,
    int offset_x,
    int offset_y
);