#pragma once
#include "config.h"
#include "datatypes.h"
#include "generate.h"
#include "memory.h"
#include "update.h"
#include "vector.h"
#include <SDL2/SDL.h>

int init_video(char *title);
// Render
void renderMap(int *map, SDL_Renderer *renderer);
void renderOutline(starSystem **systems, int arrMax, SDL_Renderer *renderer);
void renderTiles(starSystem **systems, int arrMax, SDL_Renderer *renderer);
void renderShip(SDL_Renderer *renderer, SDL_FPoint **points);
void renderTile(starSystem *sSystem);
void clearTexture(SDL_Texture *tex, SDL_Color *color);
void drawCircle(circle c, SDL_Color *color, void *pixels, int pitch);
void cleanup_video();
int initStarMap(Allocator *allocator, int *map, starSystem **systems);
void initPlayer(Allocator *allocator, ship *player, ivec2d *pos);
void initSystems(Allocator *allocator, ship *player, ivec2d *tPos,
                 starSystem **systems, int *map);
void update(Allocator *allocator, double delta, starSystem **systems,
            ship *player, int accel, ivec2d tPos, int *map);
void render(starSystem **systems, ship *player);
