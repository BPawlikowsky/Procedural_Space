#pragma once
#include "memory.h"
#include "vector.h"
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool done;
    uint64_t freq;
    uint64_t prev;
    double accumulator;
    Allocator *allocator;
    uint32_t updatesCounter;
} Args;

typedef struct {
    vec2d pos;
    double mass;
    vec2d acc;
    vec2d vel;
} Body;

typedef struct {
    float dir;
    ivec2d sector;
    vec2d sectorPos;
    int shipSize;
    Body body;
} Ship;

typedef struct {
    int r;
    ivec3d color;
} StelarObjectModel;

typedef struct {
    vec2d pos;
    int size;
    char type;
    Body body;
    StelarObjectModel model;
} Planet;

typedef struct {
    ivec2d posOnMap;
    char starType;
    int starSize;
    Planet **planets;
    int planetCount;
    Body sunBody;
    StelarObjectModel sunModel;
} StarSystem;

typedef struct {
    bool left;
    bool right;
    bool up;
    bool down;
    bool zoomIn;
    bool zoomOut;
    bool quit;
} Input;
