// VOR1 / ILS Receiver - 航向偏离指示器

#pragma once

#include<graphics.h>
#include<math.h>
#include "ege.h"
#include <iostream>
#ifndef PI
#define PI 3.14159265358979323846
#endif
void drawLine2(double width, double height, double radius, double dot2);
void drawVOR1N(double width, double height, double radius);
void drawVOR1F(double width, double height, double radius);
void drawVOR1T(double width, double height, double radius);
void drawLine1(double width, double height, double radius, double dot);
void drawVOR1(double x0, double y0, double r, double angle, int VOR1DR,double vdf);
void screwCDI(double DIAL_RADIUS, double CENTER_X, double CENTER_Y); //螺丝