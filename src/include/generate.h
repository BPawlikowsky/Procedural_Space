#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h"
#include "update.h" // IWYU pragma: keep
#include "utils.h"  // IWYU pragma: keep
#include "vector.h"

// Generate
starSystem generateSystem(Allocator *allocator, ivec2d pos, char starType, int starSize,
                          int planetCount, int planetSize);
void generateMap(int *map);
void initCircle(Body *body, int size, int orbit, Body sun);
starSystem generateSystemTile(Allocator *allocator, ivec2d tilePos, int *map);
void generateSystems(Allocator *allocator, starSystem **system, int *map);
vec2d getOrbitalVelocity(Body *body, Body *attractor);
