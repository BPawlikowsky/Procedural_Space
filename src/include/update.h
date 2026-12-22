#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h" // IWYU pragma: keep
#include "utils.h"  // IWYU pragma: keep

// Updates
void update(
    double delta,
    StarSystem **systems,
    Ship *player,
    Input *input,
    int tileSize);
