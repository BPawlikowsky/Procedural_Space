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
} args;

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
    bool left;
    bool right;
    bool up;
    bool down;
    bool quit;
} Input;
