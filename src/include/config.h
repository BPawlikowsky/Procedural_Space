#pragma once

#define TEX_SIZE 1024
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define STAR_MAP_SIZE 5
#define WORLD_W STAR_MAP_SIZE
#define WORLD_H STAR_MAP_SIZE
#define nTopSpeed 100000
#define nMaxZoom 0.40f
#define nMinZoom 0.40f
#define G 39.478
#define PHYSICS_TICK_RATE 60
#define PLAYER_MASS 10
#define TIME_SCALE 0.1

static const double GRAVITATIONAL_CONSTANT = G * TIME_SCALE;
static const double MAX_AU = 30.0;
static const double PI = 3.141592653589793;
