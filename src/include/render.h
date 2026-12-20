#pragma once
#include "config.h" // IWYU pragma: keep
#include "datatypes.h"
#include "memory.h"
#include "utils.h" // IWYU pragma: keep
#include "vector.h"
#include <SDL2/SDL.h>

typedef struct {
    SDL_FRect *rect;
    SDL_Texture *texture;
    bool visible;
    ivec2d sector;
} RenderTile;

typedef struct {
    ivec2d sector;
    vec2d sectorPos;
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
void renderMap(int *map, SDL_Renderer *renderer);
void renderOutline(RenderTile **renderTiles, int arrMax, SDL_Renderer *renderer);
void renderTiles(StarSystem **systems, RenderTile **renderTiles, int arrMax,
                 SDL_Renderer *renderer);
void renderShip(SDL_Renderer *renderer, SDL_FPoint **points);
void renderTile(StarSystem *sSystem, RenderTile *renderTile);
void clearTexture(SDL_Texture *tex, SDL_Color *color);
void drawCircle(Body body, void *pixels, int pitch, StelarObjectModel model);
void cleanup_video(void);
int initRenderTiles(Allocator *allocator, RenderTile **renderTiles);
void updateSize(int arrMax, RenderTile **renderTiles, float zoom);
void updateTilePos(Camera *cam);
void initShipModel(Allocator *allocator, Ship *ship, ShipModel *model);
void updateShipAngle(Ship *p, ShipModel *shipModel);
void render(StarSystem **systems, Camera *cam, Ship *player, ShipModel *model);
void cameraFollow(const Ship *player, Camera *camera);
