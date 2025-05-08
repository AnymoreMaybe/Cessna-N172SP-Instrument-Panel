// Attitude Indicator - 姿态指示仪

#pragma once

#include <graphics.h>
#include <cmath>
#include <stdio.h>
#include <vector>
#define MYIP "127.0.0.1"

#ifndef M_PI
#define M_PI 3.14159265358979323846

#endif

void drawAT(int x0, int y0, float r, float pitch, float roll);
void screwAtI(float CENTER_X, float CENTER_Y, float DIAL_RADIUS); 