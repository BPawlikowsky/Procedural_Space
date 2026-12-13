#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h" // IWYU pragma: keep
#include "utils.h"  // IWYU pragma: keep
#include "vector.h"

// Updates
int updateTPos(Camera *cam, starSystem **systems);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
void updateCircle(circle *c, double delta, circle sun);
void updateVelocity(circle *c, double delta);
void updatePlayerGrav(ship *player, starSystem **systems, int arrMax, double delta);
// updates-controls
void updateControls(ship *player, const Input *input, float delta, int tileSize);
void shiftTilesLeft(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesRight(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesUp(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesDown(ivec2d tPos, starSystem **systems, int arrMax);
void update(double delta, starSystem **systems, ship *player, Camera *cam);
