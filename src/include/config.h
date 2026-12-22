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
#define PLAYER_MASS 10.0
#define TIME_SCALE 0.1
#define SUN_MASS 332900.0
#define VISUAL_PLANET_SCALING 10
static const double SHIP_MIN_HEADING_SPEED = 0.00001;

static const double GRAVITATIONAL_CONSTANT = G * TIME_SCALE;
static const double MAX_AU = 30.0;
static const double PI = 3.141592653589793;
