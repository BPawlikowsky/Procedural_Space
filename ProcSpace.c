#include "include/ProcSpace.h"
#include "include/config.h"
#include "include/datatypes.h"
#include "include/memory.h"
#include "include/render.h"
#include <stdio.h>

ivec2d pos = {(14 * TEX_SIZE) + 250, 1 * TEX_SIZE};
int accel = 200;

ivec2d tPos = {0, 0};
char *title = "Procedural Space";
uint32_t lastTick, currentTick;
ship player;
int *map;
starSystem **systems;

SDL_Color sun_color = {255, 255, 0, 255};
circle sun = {.pos = {(int)(TEX_SIZE / 2), (int)(TEX_SIZE / 2)},
              .r = 30,
              .mass = 5000,
              .orbit = 0,
              .acc = {0, 0},
              .vel = {0, 0},
              .color = &sun_color};

typedef struct {
  int done;
  int frames;
  double milis;
} args;

void loop(Allocator *allocator, args *a);

size_t TOTAL_MEM = 1024 * 1024 * 45;

int main(void) {
  Allocator allocator = allocator_init(TOTAL_MEM);
  AllocatorPtr systems_ptr =
      allocator_alloc(&allocator, sizeof(starSystem *) * STAR_MAP_SIZE);
  if (systems_ptr.size < 0) {
    printf("Could not allocate systems");
  }
  systems = systems_ptr.ptr;

  AllocatorPtr map_ptr =
      allocator_alloc(&allocator, sizeof(int) * TEX_SIZE * TEX_SIZE);
  if (map_ptr.size == 0) {
    printf("Could not allocate map\n");
  }
  map = map_ptr.ptr;

  for (int i = 0; i < STAR_MAP_SIZE; i++) {
    AllocatorPtr ptr =
        allocator_alloc(&allocator, sizeof(starSystem) * STAR_MAP_SIZE);
    if (ptr.size == 0) {
      printf("Could not allocate system no. %i\n", i);
    }
    systems[i] = ptr.ptr;
  }

  // Init Video
  if (init_video(title)) {
    printf("Could not initialize video!\n");
    return 1;
  }

  printf("%i\n", *map);
  if (initStarMap(&allocator, map, systems)) {
    printf("Error generating map\n");
    return 1;
  }

  // Generate "galaxy" map from nState seed
  generateMap(map);

  char *path = "generateMap.txt";
  FILE *fp = fopen(path, "w");

  if (fp == NULL) {
    printf("Could not open generateMap.txt");
    return -1;
  }

  for (int i = 0; i < TEX_SIZE * TEX_SIZE; i++) {
    fprintf(fp, "%c ", map[i]);
  }

  fclose(fp);

  // Time tracking
  currentTick = lastTick = SDL_GetTicks();
  int frames = 0;
  double milis = 0.0f;

  initPlayer(&allocator, &player, &pos);
  initSystems(&allocator, &player, &tPos, systems, map);

  printf("initialization finished.\n");

  SDL_bool done = SDL_FALSE;
  AllocatorPtr args_ptr = allocator_alloc(&allocator, sizeof(args));
  args *a = args_ptr.ptr;
  a->done = done;
  a->frames = frames;

  a->milis = milis;

  while (a->done == SDL_FALSE) {
    loop(&allocator, a);
  }

  cleanup_video();
  allocator_free(&allocator, args_ptr);
  allocator_free(&allocator, map_ptr);
  allocator_free(&allocator, systems_ptr);
  allocator_destroy(&allocator);
  return 0;
}

void loop(Allocator *allocator, args *a) {
  SDL_Event event;
  printf("done: %d, frames: %d, milis: %f\n", a->done, a->frames, a->milis);

  double delta;
  delta = (double)((currentTick - lastTick) * 0.00001f);

  lastTick = currentTick;

  update(allocator, delta, systems, &player, accel, tPos, map);
  if (a->frames % 2 == 0) {
    render(systems, &player);
  }

  // Time tracking
  currentTick = SDL_GetTicks();
  (a->milis) += delta * 100;
  (a->frames)++;
  if (a->milis >= 1.0f) {

    a->milis = 0.0f;
    a->frames = 0;
  }

  // Event polling
  while (SDL_PollEvent(&event))
    if (event.type == SDL_QUIT)
      a->done = SDL_TRUE;
}
