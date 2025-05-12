// Exhaust Gas Temperature and Fuel Flow - 排气温度燃油流量表

#pragma once

#include <graphics.h>
#include <windows.h>
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void drawTFF(double centerX, double centerY, double dialRadius, double engine);
double updateinputFFI(double current_heading);
void screwFFI(double centerX, double centerY, double dialRadius);
void innerCircleFFI(double centerX, double centerY, double dialRadius);
void outerCircleFFI(double CENTER_X, double CENTER_Y, double DIAL_RADIUS);
void drawScaleFFI1(double centerX, double centerY, double dialRadius);
void drawScaleFFI2(double centerX, double centerY, double dialRadius);
void drawnumbersFFI(double centerX, double centerY, double dialRadius);
void anniuFFI(double centerX, double centerY, double dialRadius);
void buttonFFI(double centerX, double centerY, double dialRadius);
void leftheadFFI(double current_heading, double centerX, double centerY, double dialRadius);
void rightheadFFI(double current_heading, double centerX, double centerY, double dialRadius,double engine);


