// Fuel - 油量表
#pragma once

#include <graphics.h>
#include <windows.h>
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void drawFUI(double centerX, double centerY, double dialRadius, double left,double right);
double updateinputFQI(double current_heading);
void screwFQI(double centerX, double centerY, double dialRadius);
void innerCircleFQI1(double centerX, double centerY, double dialRadius);
void outerCircleFQI1(double CENTER_X, double CENTER_Y, double DIAL_RADIUS);
void drawScaleFQI1(double centerX, double centerY, double dialRadius);
void drawScaleFQI2(double centerX, double centerY, double dialRadius);
void drawnumbersFQI(double centerX, double centerY, double dialRadius);
void buttonFQI(double centerX, double centerY, double dialRadius);
void leftheadFQI(double current_heading, double centerX, double centerY, double dialRadius,double left);
void rightheadFQI(double current_heading, double centerX, double centerY, double dialRadius,double right);




