#pragma once
#include "config.h"
#include "datatypes.h"
#include "memory.h"
#include "utils.h"
#include "vector.h"
#include <SDL2/SDL.h>

typedef struct {
  SDL_Rect *rect;
  SDL_Texture *texture;
} RenderTile;

typedef struct {
  ivec2d sector;
  ivec2d position;
  float zoom;
  int arrMax;
  int arrDim;
  RenderTile **renderTiles;
} Camera;

typedef struct {
  SDL_FPoint **points;
  SDL_FPoint **pointsd;
} ShipModel;

int init_video(char *title);
// Render
void renderMap(int *map, SDL_Renderer *renderer);
void renderOutline(RenderTile **renderTiles, int arrMax,
                   SDL_Renderer *renderer);
void renderTiles(starSystem *systems, RenderTile **renderTiles, int arrMax,
                 SDL_Renderer *renderer);
void renderShip(SDL_Renderer *renderer, SDL_FPoint **points);
void renderTile(starSystem *sSystem, RenderTile *renderTile);
void clearTexture(SDL_Texture *tex, SDL_Color *color);
void drawCircle(circle c, ivec3d color, void *pixels, int pitch);
void cleanup_video();
int initStarMap(Allocator *allocator, int *map, RenderTile **renderTiles);
void initPlayer(Allocator *allocator, ship *player, ivec2d *pos);
void render(starSystem **systems, ship *player, Camera *cam, ShipModel *model);
void updateSize(int arrMax, RenderTile **renderTiles, float zoom);
void updateTilePos(ship *player, RenderTile **renderTiles, ivec2d tPos,
                   float zoom, int arrMax);
void updateTextures(starSystem **systems, RenderTile **renderTiles, int arrMax);
void initShipModel(Allocator *allocator, ship *ship, ShipModel *model,
                   Camera *camera);