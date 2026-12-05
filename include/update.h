#pragma once
#include "config.h"
#include "datatypes.h"
#include "generate.h"
#include "memory.h"
#include "utils.h"
#include "vector.h"

// Updates
void updateArrDims(float zoom, int *arrDim);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
void updateSize(int arrMax, starSystem **systems, float zoom);
int updateTPos(Allocator *allocator, ship *player, ivec2d *tPos,
               starSystem **systems, int *map, int arrMax);
void updateTilePos(ship *player, starSystem **systems, ivec2d tPos, float zoom,
                   int arrMax);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
void updateTiles(Allocator *allocator, ivec2d *tPos, starSystem **systems,
                 int *map, int arrMax);
void updateCircle(circle *c, double delta, circle sun);
void updateVelocity(circle *c, double delta);
void updateTexture(int x, int y);
void updateTextures(starSystem **systems, int arrMax);
void updateShipAngle(ship *p);
void updatePlayerGrav(ship *player, starSystem **systems, int arrMax,
                      double delta);
// updates-controls
void updateControls(ship *player, int accel, float delta);
void shiftTilesLeft(Allocator *allocator, ivec2d tPos, starSystem **systems,
                    int *map, int arrMax);
void shiftTilesRight(Allocator *allocator, ivec2d tPos, starSystem **systems,
                     int *map, int arrMax);
void shiftTilesUp(Allocator *allocator, ivec2d tPos, starSystem **systems,
                  int *map, int arrMax);
void shiftTilesDown(Allocator *allocator, ivec2d tPos, starSystem **systems,
                    int *map, int arrMax);
