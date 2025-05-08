// VOR2 Receiver  - 下滑道指示仪

#pragma once

#include<graphics.h>
#include<math.h>
#include "ege.h"
#include <iostream>
#ifndef PI
#define PI 3.14159265358979323846
#endif
void drawVOR2N(double width, double height, double radius);
void drawVOR2F(double width, double height, double radius);
void drawVOR2T(double width, double height, double radius);
void drawVOR1Line1(double width, double height, double radius, double dot);
void drawVOR2(double x0, double y0, double r, double angle,int VOR2DR);
void screwGSI(double DIAL_RADIUS, double CENTER_X, double CENTER_Y);//螺丝