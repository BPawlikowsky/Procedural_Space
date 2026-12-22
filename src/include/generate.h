#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h"
#include "update.h" // IWYU pragma: keep
#include "utils.h"  // IWYU pragma: keep
#include "vector.h"

// Generate
StarSystem generateSystem(
    Allocator *allocator,
    ivec2d pos,
    char starType,
    int starSize,
    int planetCount,
    int planetSize);
void generateMap(int *map);
void initCircle(
    Body *body, int size, int orbit, Body sun, StelarObjectModel *model);
StarSystem generateSystemTile(Allocator *allocator, ivec2d tilePos, int *map);
void generateSystems(Allocator *allocator, StarSystem **system, int *map);
vec2d getOrbitalVelocity(Body *body, Body *attractor);
