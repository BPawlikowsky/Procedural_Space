#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"

// Utils
int intRange(int oldMin, int oldMax, int newMin, int newMax, int value);
float floatRange(
    float oldMin, float oldMax, float newMin, float newMax, float value);
double doubleRange(
    double oldMin, double oldMax, double newMin, double newMax, double value);
int generateRand(int nMin, int nMax, uint32_t nState);
uint32_t Lehmer32(uint32_t state);
void gravity(Body *body, Body sun, StelarObjectModel sunModel);
float zoomCalc(Ship *player);
double fromAU(double val);
double toAU(double val);
