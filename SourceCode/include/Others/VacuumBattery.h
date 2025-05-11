// Vacuum Pressure and Battery Ammeter - 真空空压电池电量表

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <graphics.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void drawVBT(double circle_x, double circle_y, double circle_r, double angle, double angle2);
void g2(double circle_x, double circle_y, double circle_r);
void drawScale1(double circle_x, double circle_y,double circle_r);
void drawScale2(double circle_x, double circle_y, double circle_r);
void leftzhizhen(double circle_x, double circle_y, double circle_r, double angle);
void rightzhizhen(double circle_x, double circle_y, double circle_r, double angle);
void cover(double circle_x, double circle_y, double circle_r);
void screwcVBT(double centerX, double centerY, double dialRadius);
