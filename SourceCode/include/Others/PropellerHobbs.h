// Propeller RPM and Hobbs Meter - 引擎转速表
#pragma once

#include <graphics.h>
#include <cmath>
#include <stdio.h>

void drawPHI(int x0, int y0, int r0, double engineRPM);
void draw_frameworkPHI();
void draw_pointerPHI(double radin);
void draw_kuangPHI();
void screwPHI();
void numberPanelPHI();