#pragma once
#include "config.h"
#include "datatypes.h"
#include "render.h"
#include "update.h"
#include "utils.h"
#include "vector.h"
#include <SDL2/SDL.h>

// Generate
starSystem generateTile(Allocator *allocator, ivec2d tilePos, int *map,
                        SDL_Texture *tex);
starSystem generateSystem(Allocator *allocator, ivec2d pos, char starType,
                          int starSize, int planetCount, int planetSize,
                          SDL_Texture *tex);
void generateMap(int *map);
void initCircle(Allocator *allocator, circle *c, float mass, int orbit,
                circle sun);
float testOrbit(circle c, circle sun, double delta);
