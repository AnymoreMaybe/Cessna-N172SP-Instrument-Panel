// TurnCoordinator - 转弯指示表
#pragma once

#include <graphics.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ege.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void g(double circle_x, double circle_y, double circle_r);
void rightrevolve(double circle_x, double circle_y, double circle_r, double angle);
void rightellipse(double circle_x, double circle_y, double circle_r, double angle1);
void drawTC(double x0, double y0, double r,double turn_rate, double turn_rate2);
void screwTC(double centerX, double centerY, double dialRadius);