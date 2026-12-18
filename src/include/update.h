#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h" // IWYU pragma: keep
#include "utils.h"  // IWYU pragma: keep

// Updates
void updateTileCirclesPos(starSystem **systems, double delta);
void updateCircle(Body *body, double delta, Body sun);
void updateVelocity(Body *body, double delta);
void updatePlayerGrav(Ship *player, starSystem **systems, double delta);
void updateControls(Ship *player, const Input *input, float delta, int tileSize);
void update(double delta, starSystem **systems, Ship *player);
