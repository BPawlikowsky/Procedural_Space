
#pragma once
#include "datatypes.h"
#include "render.h"

void printLog(const Camera *cam, const ship *ship, starSystem **system, const Allocator *allocator);
void logSystemGrid(int arrMax, starSystem ***systems);
