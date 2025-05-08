// Oil Temperature and Pressure    - 油温油压表
#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void drawOTP(double circle_x, double circle_y, double circle_r, double angle, double angle2);
void g3(double circle_x, double circle_y, double circle_r);
void drawScale3(double circle_x, double circle_y, double circle_r);
void drawScale4(double circle_x, double circle_y, double circle_r);
void leftzhizhen1(double circle_x, double circle_y, double circle_r, double angle);
void rightzhizhen1(double circle_x, double circle_y, double circle_r, double angle);
void cover2(double circle_x, double circle_y, double circle_r);
void screwc(double centerX, double centerY, double dialRadius);