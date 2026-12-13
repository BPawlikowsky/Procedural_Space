#pragma once
#include "vector.h"
#include <SDL2/SDL.h>
#include <stdbool.h>

typedef struct {
    fvec2d pos;
    int r;
    float mass;
    int orbit;
    fvec2d acc;
    fvec2d vel;
    ivec3d color;
} circle;

typedef struct {
    float dir;
    ivec2d sector;
    fvec2d pos;
    fvec2d acc;
    fvec2d vel;
    int shipSize;
} ship;

typedef struct {
    ivec2d pos;
    int size;
    char type;
    circle c;
} planet;

typedef struct {
    ivec2d posOnMap;
    char starType;
    int starSize;
    planet **planets;
    int planetCount;
    circle sun;
} starSystem;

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

typedef struct {
    bool left;
    bool right;
    bool up;
    bool down;
    bool quit;
} Input;
