#pragma once
#include "datatypes.h"
#include "render.h" // IWYU pragma: keep

void printLog(const Camera *cam, const ship *ship, starSystem **system, const Allocator *allocator);
void logDebug(const char *str, ...);
void logSystemGrid(int arrMax, starSystem ***systems);
