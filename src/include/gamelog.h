
#pragma once
#include "datatypes.h"
#include "render.h"

void printLog(
    const Camera *cam, const Ship *ship, StarSystem **system, const Args *a);
void logSystemGrid(int arrMax, StarSystem ***systems);
