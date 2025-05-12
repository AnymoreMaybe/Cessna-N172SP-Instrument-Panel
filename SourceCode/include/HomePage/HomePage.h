// 主页面

#pragma once

#include <graphics.h>

#include "AttitudeIndicator.h"
#include "Altimeter.h"
#include "AirspeedIndicator.h"
#include "HeadingIndicator.h"
#include "VerticalSpeedIndicator.h"
#include "TurnCoordinator.h"

#include "ADF.h"
#include "Chronometer.h"
#include "Fuel.h"
#include "TempPress.h"
#include "TempFlow.h"
#include "VacuumBattery.h"
#include "VOR1.h"
#include "VOR2.h"
#include "PropellerHobbs.h"

void drawHomePage(float width, float height);
void bigshadow(float  CENTER_X, float CENTER_Y, float DIAL_RADIUS);
void smallscrew(float CENTER_X, float CENTER_Y, float DIAL_RADIUS);
void shadowHomepage(float CENTER_X, float CENTER_Y, float DIAL_RADIUS);
void bkshapeHomepage(float x, float y, float h);
void numberHomepage(float x, float y, float h);
void buttonHomepage(float x, float y, float h, float button_x);
void drawPanle(float x, float y, float h);