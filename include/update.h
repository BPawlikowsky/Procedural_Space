#pragma once
#include "config.h"
#include "datatypes.h"
#include "generate.h"
#include "memory.h"
#include "render.h"
#include "utils.h"
#include "vector.h"

// Updates
void updateArrDims(float zoom, int *arrDim);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
int updateTPos(Allocator *allocator, ship *player, ivec2d *tPos,
               starSystem **systems, int *map, int arrMax);
void updateTileCirclesPos(starSystem **systems, double delta, int arrMax);
void updateCircle(circle *c, double delta, circle sun);
void updateVelocity(circle *c, double delta);
void updateShipAngle(ship *p, ShipModel *shipModel);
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
void update(Allocator *allocator, double delta, starSystem **systems,
            ship *player, ivec2d tPos, int *map, Camera *cam, ShipModel *model);
void updateTiles(Allocator *allocator, ivec2d *tPos, starSystem **systems,
                 int *map, int arrMax);
starSystem generateTile(Allocator *allocator, ivec2d tilePos, int *map);