#pragma once
#include "config.h"
#include "datatypes.h"
#include "memory.h"
#include "render.h"
#include "utils.h"
#include "vector.h"

// Updates
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
int updateTPos(Camera *cam, starSystem **systems);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
void updateCircle(circle *c, double delta, circle sun);
void updateVelocity(circle *c, double delta);
void updateShipAngle(ship *p, ShipModel *shipModel);
void updatePlayerGrav(ship *player, starSystem **systems, int arrMax,
                      double delta);
// updates-controls
void updateControls(ship *player, float delta, int tileSize);
void shiftTilesLeft(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesRight(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesUp(ivec2d tPos, starSystem **systems, int arrMax);
void shiftTilesDown(ivec2d tPos, starSystem **systems, int arrMax);
void update(double delta, starSystem **systems, ship *player, Camera *cam);