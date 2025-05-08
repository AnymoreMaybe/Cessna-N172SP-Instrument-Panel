// ADF (Automatic Direction Finder) Receiver - 空中定向方位指示计

#pragma once

#include<graphics.h>
#include<math.h>
#include "ege.h"
#include <iostream>
#ifndef PI
#define PI 3.14159265358979323846
#endif

void drawADF(double x0, double y0, double r, double angle);
void screwADF(double DIAL_RADIUS, double CENTER_X, double CENTER_Y);//螺丝



