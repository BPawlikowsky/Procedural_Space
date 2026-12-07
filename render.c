#include "include/render.h"

SDL_Rect r;
SDL_Color background = {0, 0, 0, 255};
SDL_Color sunColor = {255, 255, 0, 255};
SDL_Color grey = {100, 100, 100, 255};
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Rect systems_rect = {.h = TEX_SIZE, .w = TEX_SIZE};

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

RenderTile generateTexture(int x, int y) {
  // SDL_Color red = {255, 0, 0, 255};
  // SDL_Color green = {0, 255, 0, 255};
  // SDL_Color blue = {0, 0, 255, 255};
  // SDL_Color white = {255, 255, 255, 255};

  SDL_Rect *rect = &systems_rect;
  SDL_Texture *texture =
      SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                        SDL_TEXTUREACCESS_STREAMING, TEX_SIZE, TEX_SIZE);
  if (texture == NULL) {
    printf("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
    RenderTile result = {.rect = NULL, .texture = NULL};
    return result;
  }
  if (SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
    printf("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
    RenderTile result = {.rect = NULL, .texture = NULL};
    return result;
  }
  RenderTile result = {.rect = rect, .texture = texture};
  return result;
}

int initStarMap(Allocator *allocator, int *map, RenderTile **renderTiles) {
  // Initialize render tiles positions
  for (int x = 0; x < STAR_MAP_SIZE; x++) {
    for (int y = 0; y < STAR_MAP_SIZE; y++) {
      renderTiles[x][y] = generateTexture(x, y);
    }
  }
  return 0;
}

void initShipModel(Allocator *allocator, ship *ship, ShipModel *model,
                   Camera *camera) {
  ship->shipSize = 15.0;

  AllocatorPtr points_ptr =
      allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
  model->points = points_ptr.ptr;
  AllocatorPtr pointsd_ptr =
      allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
  model->pointsd = pointsd_ptr.ptr;

  for (int i = 0; i < 6; i++) {
    AllocatorPtr point_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
    model->points[i] = point_ptr.ptr;
    AllocatorPtr pointd_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
    model->pointsd[i] = pointd_ptr.ptr;
  }

  model->points[0]->x = (ship->shipSize * camera->zoom);
  model->points[0]->y = 0;
  model->points[1]->x = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[1]->y = (ship->shipSize * 0.5 * camera->zoom);
  model->points[2]->x = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[2]->y = (ship->shipSize * 0.5 * camera->zoom);
  model->points[3]->x = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[3]->y = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[4]->x = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[4]->y = -(ship->shipSize * 0.5 * camera->zoom);
  model->points[5]->x = (ship->shipSize * camera->zoom);
  model->points[5]->y = 0;
}

void initPlayer(Allocator *allocator, ship *player, ivec2d *pos) {

  player->pos.x = pos->x;
  player->pos.y = pos->y;
}

void render(starSystem **systems, ship *player, Camera *cam, ShipModel *model) {
  // Clear screen
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);

  // updateTilePos(player, systems, tPos, cam->zoom, cam->arrMax);
  updateSize(cam->arrMax, cam->renderTiles, cam->zoom);

  renderTiles(*systems, cam->renderTiles, cam->arrMax, renderer);

  renderOutline(cam->renderTiles, cam->arrMax, renderer);

  // Render Player
  renderShip(renderer, model->pointsd);

  SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
  float scale = 0.007;
  SDL_RenderDrawPoint(renderer, (player->vel.x * scale * cam->zoom) + 400,
                      (player->vel.y * scale * cam->zoom) + 300);
  // Render buffer
  SDL_RenderPresent(renderer);
}

void renderTiles(starSystem *systems, RenderTile **renderTiles, int arrMax,
                 SDL_Renderer *renderer) {
  SDL_Color clear = {0, 0, 0, 0};
  for (int x = 0; x < arrMax; x++)
    for (int y = 0; y < arrMax; y++) {
      clearTexture(renderTiles[x][y].texture, &clear);
      renderTile(systems, &renderTiles[x][y]);
      SDL_RenderCopy(renderer, renderTiles[x][y].texture, NULL,
                     renderTiles[x][y].rect);
    }
}

void renderOutline(RenderTile **renderTiles, int arrMax,
                   SDL_Renderer *renderer) {
  SDL_SetRenderDrawColor(renderer, 20, 20, 20, SDL_ALPHA_OPAQUE);
  for (int x = 0; x < arrMax; x++)
    for (int y = 0; y < arrMax; y++)
      SDL_RenderDrawRect(renderer, renderTiles[x][y].rect);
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

void renderTile(starSystem *sSystem, RenderTile *renderTile) {
  if (sSystem->starSize != 0) {
    void *pixels;
    int pitch;
    if (SDL_LockTexture(renderTile->texture, NULL, &pixels, &pitch) == 0) {
      drawCircle(sSystem->sun, sSystem->sun.color, pixels, pitch);
      for (int i = 0; i < sSystem->planetCount; i++) {
        drawCircle(sSystem->planets[i]->c, sSystem->planets[i]->c.color, pixels,
                   pitch);
      }
      SDL_UnlockTexture(renderTile->texture);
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

void drawCircle(circle c, ivec3d color, void *pixels, int pitch) {
  int ALPHA = 255;
  for (int fill = 0; fill < c.r; fill++)
    for (float t = 0.0; t < 2 * 3.142; t += 1.0 / c.r) {
      int x = c.pos.x;
      int y = c.pos.y;
      x += fill * cos(t);
      y += fill * sin(t);

      if (x < TEX_SIZE && x > 0 && y < TEX_SIZE && y > 0) {
        Uint32 *dst = (Uint32 *)((Uint8 *)pixels + y * pitch);
        dst += x;
        *dst = ((color.x << 16) | (color.y << 8) | (color.z)) << 8 | (ALPHA);
      }
    }
}

void cleanup_video() {
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
}

void updateSize(int arrMax, RenderTile **renderTiles, float zoom) {
  for (int x = 0; x < arrMax; x++)
    for (int y = 0; y < arrMax; y++) {
      renderTiles[x][y].rect->w = (int)(TEX_SIZE * zoom);
      renderTiles[x][y].rect->h = (int)(TEX_SIZE * zoom);
    }
}

void updateTilePos(ship *player, RenderTile **renderTiles, ivec2d tPos,
                   float zoom, int arrMax) {
  int width = TEX_SIZE;
  int height = TEX_SIZE;
  ivec2d vtemp = tPos;
  int px = (player->pos.x - (vtemp.x * width)) * zoom;
  int py = (player->pos.y - (vtemp.y * height)) * zoom;
  int halfWidth = (int)(width / 2);
  int halfHeight = (int)(height / 2);

  int arrMin = 0;
  int arrHalf = (int)((arrMax - 1) / 2);
  int zero = intRange(-arrHalf, arrHalf, arrMin, arrMax - 1, 0);
  if (zero >= 0) {
    renderTiles[zero][zero].rect->x =
        width - px - ((TEX_SIZE - SCREEN_WIDTH) / 2);
    renderTiles[zero][zero].rect->y =
        height - py - ((TEX_SIZE - SCREEN_HEIGHT) / 2);
    renderTiles[zero][zero].rect->x = intRange(0, width, -halfWidth, halfWidth,
                                               renderTiles[zero][zero].rect->x);
    renderTiles[zero][zero].rect->y = intRange(
        0, height, -halfHeight, halfHeight, renderTiles[zero][zero].rect->y);
  }

  for (int x = 0; x < arrMax; x++) {
    for (int y = 0; y < arrMax; y++) {
      int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
      int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
      if (zero >= 0) {
        renderTiles[x][y].rect->x = renderTiles[zero][zero].rect->x +
                                    (renderTiles[zero][zero].rect->w * tempx);
        renderTiles[x][y].rect->y = renderTiles[zero][zero].rect->y +
                                    (renderTiles[zero][zero].rect->h * tempy);
      }
    }
  }
}

void updateTextures(starSystem **systems, RenderTile **renderTiles,
                    int arrMax) {
  // Prepaire Textures
  for (int x = 0; x < arrMax; x++) {
    for (int y = 0; y < arrMax; y++) {
      renderTile(&systems[x][y], &renderTiles[x][y]);
    }
  }
}