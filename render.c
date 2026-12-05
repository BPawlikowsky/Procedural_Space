#include "include/render.h"

SDL_Rect r;
SDL_Color background = {0, 0, 0, 255};
SDL_Color sunColor = {255, 255, 0, 255};
SDL_Color grey = {100, 100, 100, 255};
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Rect systems_rect = {.h = TEX_SIZE, .w = TEX_SIZE};

float zoom = 0.4f;
int arrDim = 2;
int arrMax = STAR_MAP_SIZE;

int init_video(char *title) {
  if (SDL_Init(SDL_INIT_VIDEO) != 0) {
    printf("Error initializing SDL! %s\n", SDL_GetError());
    return 1;
  }

  window =
      SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                       SCREEN_WIDTH, SCREEN_HEIGHT, 0);
  if (!window) {
    printf("Error creating window: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  Uint32 renderFlags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
  renderer = SDL_CreateRenderer(window, -1, renderFlags);
  if (!renderer) {
    printf("Error creating renderer: %s\n", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  return 0;
}

int initStarMap(Allocator *allocator, int *map, starSystem **systems) {
  // Initialize render tiles positions
  for (int x = 0; x < STAR_MAP_SIZE; x++) {
    for (int y = 0; y < STAR_MAP_SIZE; y++) {
      systems[x][y].rect = &systems_rect;
      systems[x][y].texture =
          SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                            SDL_TEXTUREACCESS_STREAMING, TEX_SIZE, TEX_SIZE);
      if (systems[x][y].texture == NULL) {
        printf("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        return 1;
      }
      if (SDL_SetTextureBlendMode(systems[x][y].texture, SDL_BLENDMODE_BLEND)) {
        printf("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        return 1;
      }
    }
  }
  return 0;
}

void initPlayer(Allocator *allocator, ship *player, ivec2d *pos) {

  player->pos.x = pos->x;
  player->pos.y = pos->y;
  player->shipSize = 15.0;

  AllocatorPtr points_ptr =
      allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
  player->points = points_ptr.ptr;
  AllocatorPtr pointsd_ptr =
      allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
  player->pointsd = pointsd_ptr.ptr;

  for (int i = 0; i < 6; i++) {
    AllocatorPtr point_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
    player->points[i] = point_ptr.ptr;
    AllocatorPtr pointd_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
    player->pointsd[i] = pointd_ptr.ptr;
  }

  player->points[0]->x = (player->shipSize * zoom);
  player->points[0]->y = 0;
  player->points[1]->x = -(player->shipSize * 0.5 * zoom);
  player->points[1]->y = (player->shipSize * 0.5 * zoom);
  player->points[2]->x = -(player->shipSize * 0.5 * zoom);
  player->points[2]->y = (player->shipSize * 0.5 * zoom);
  player->points[3]->x = -(player->shipSize * 0.5 * zoom);
  player->points[3]->y = -(player->shipSize * 0.5 * zoom);
  player->points[4]->x = -(player->shipSize * 0.5 * zoom);
  player->points[4]->y = -(player->shipSize * 0.5 * zoom);
  player->points[5]->x = (player->shipSize * zoom);
  player->points[5]->y = 0;
}

void initSystems(Allocator *allocator, ship *player, ivec2d *tPos,
                 starSystem **systems, int *map) {
  tPos->x = (int)(player->pos.x / TEX_SIZE);
  tPos->y = (int)(player->pos.y / TEX_SIZE);
  updateArrDims(zoom, &arrDim);
  arrMax = (2 * arrDim) - 1;
  updateSize(arrMax, systems, zoom);
  updateTilePos(player, systems, *tPos, zoom, arrMax);
  updateTiles(allocator, tPos, systems, map, arrMax);
}

void update(Allocator *allocator, double delta, starSystem **systems,
            ship *player, int accel, ivec2d tPos, int *map) {
  updatePlayerGrav(player, systems, arrMax, delta);
  updateControls(player, accel, delta);
  updateShipAngle(player);

  updateArrDims(zoom, &arrDim);
  arrMax = (2 * arrDim) - 1;
  zoom = zoomCalc(player);
  updateTPos(allocator, player, &tPos, systems, map, arrMax);

  updateSize(arrMax, systems, zoom);
  updateTilePos(player, systems, tPos, zoom, arrMax);

  updateTileCirclesPos(systems, delta, arrMax);
}

void render(starSystem **systems, ship *player) {
  // Clear screen
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  renderTiles(systems, arrMax, renderer);

  renderOutline(systems, arrMax, renderer);

  // Render Player
  renderShip(renderer, player->pointsd);

  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
  float scale = 0.007;
  SDL_RenderDrawPoint(renderer, (player->vel.x * scale * zoom) + 400,
                      (player->vel.y * scale * zoom) + 300);
  // Render buffer
  SDL_RenderPresent(renderer);
}

void renderTiles(starSystem **systems, int arrMax, SDL_Renderer *renderer) {
  SDL_Color clear = {0, 0, 0, 0};
  for (int x = 0; x < arrMax; x++)
    for (int y = 0; y < arrMax; y++) {
      clearTexture(systems[x][y].texture, &clear);
      renderTile(&systems[x][y]);
      SDL_RenderCopy(renderer, systems[x][y].texture, NULL, systems[x][y].rect);
    }
}

void renderOutline(starSystem **systems, int arrMax, SDL_Renderer *renderer) {
  SDL_SetRenderDrawColor(renderer, 20, 20, 20, SDL_ALPHA_OPAQUE);
  for (int x = 0; x < arrMax; x++)
    for (int y = 0; y < arrMax; y++)
      SDL_RenderDrawRect(renderer, systems[x][y].rect);
}

void renderMap(int *map, SDL_Renderer *renderer) {
  // Render Map
  for (int x = 0; x < SCREEN_WIDTH; x++) {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
      switch (map[x + (SCREEN_HEIGHT * y)]) {
      case 'S': {
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
      } break;
      case 'R': {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, SDL_ALPHA_OPAQUE);
      } break;
      case 'G': {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, SDL_ALPHA_OPAQUE);
      } break;
      case 'B': {
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
      } break;
      case 'W': {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
      } break;
      }
      SDL_RenderDrawPoint(renderer, x, y);
    }
  }
}

void renderTile(starSystem *sSystem) {
  if (sSystem->starSize != 0) {
    void *pixels;
    int pitch;
    if (SDL_LockTexture(sSystem->texture, NULL, &pixels, &pitch) == 0) {
      drawCircle(*sSystem->sun, sSystem->sun->color, pixels, pitch);
      for (int i = 0; i < sSystem->planetCount; i++) {
        drawCircle(sSystem->planets[i]->c, sSystem->planets[i]->c.color, pixels,
                   pitch);
      }
      SDL_UnlockTexture(sSystem->texture);
    } else
      printf("[renderTile][%d][%d] Failed to lock texture: %s\n",
             sSystem->posOnMap.x, sSystem->posOnMap.y, SDL_GetError());
  }
}

void renderShip(SDL_Renderer *renderer, SDL_FPoint **points) {
  SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
  SDL_RenderDrawLinesF(renderer, *points, 6);
}

void clearTexture(SDL_Texture *tex, SDL_Color *color) {
  void *pixels;
  int pitch;
  if (SDL_LockTexture(tex, NULL, &pixels, &pitch) == 0) {
    for (int i = 0; i < TEX_SIZE; i++) {
      Uint32 *dst = (Uint32 *)((Uint8 *)pixels + i * pitch);
      for (int j = 0; j < TEX_SIZE; j++) {
        // printf("[%d][%d] %d\n", i, j, *dst);
        *dst++ =
            ((color->r << 16) | (color->g << 8) | (color->b)) << 8 | (color->a);
      }
    }

    SDL_UnlockTexture(tex);
  } else
    printf("[Clear Texture] Failed to lock texture: %s\n", SDL_GetError());
}

void drawCircle(circle c, SDL_Color *color, void *pixels, int pitch) {
  for (int fill = 0; fill < c.r; fill++)
    for (float t = 0.0; t < 2 * 3.142; t += 1.0 / c.r) {
      int x = c.pos.x;
      int y = c.pos.y;
      x += fill * cos(t);
      y += fill * sin(t);

      if (x < TEX_SIZE && x > 0 && y < TEX_SIZE && y > 0) {
        Uint32 *dst = (Uint32 *)((Uint8 *)pixels + y * pitch);
        dst += x;
        *dst =
            ((color->r << 16) | (color->g << 8) | (color->b)) << 8 | (color->a);
      }
    }
}

void cleanup_video() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}
