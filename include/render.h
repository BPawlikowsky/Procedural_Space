#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h"
#include "utils.h" // IWYU pragma: keep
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
    RenderTile **renderTiles;
} Camera;

typedef struct {
    SDL_FPoint **points;
    SDL_FPoint **pointsd;
} ShipModel;
int init_video(char *title);
// Render
void renderMap(int *map, SDL_Renderer *renderer);
void renderOutline(RenderTile **renderTiles, int arrMax, SDL_Renderer *renderer);
void renderTiles(starSystem **systems, RenderTile **renderTiles, int arrMax,
                 SDL_Renderer *renderer);
void renderShip(SDL_Renderer *renderer, SDL_FPoint **points);
void renderTile(starSystem *sSystem, RenderTile *renderTile);
void clearTexture(SDL_Texture *tex, SDL_Color *color);
void drawCircle(circle c, ivec3d color, void *pixels, int pitch);
void cleanup_video(void);
int initRenderTiles(Allocator *allocator, RenderTile **renderTiles);
void updateSize(int arrMax, RenderTile **renderTiles, float zoom);
void updateTilePos(Camera *cam);
void initShipModel(Allocator *allocator, ship *ship, ShipModel *model);
void updateShipAngle(ship *p, ShipModel *shipModel);
void render(starSystem **systems, Camera *cam, ship *player, ShipModel *model);
