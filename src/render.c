#include "include/render.h"
#include "include/logger.h"
#include "include/transform2d.h"

static const vec2d SHIP_SHAPE[] = {
    {1.0, 0.0},   // nose
    {-0.5, 0.5},  // rear right (+y is down on screen)
    {-0.5, -0.5}, // rear left
    {1.0, 0.0},   // back to the nose, closing the outline
};
#define SHIP_VERTS (int)(sizeof SHIP_SHAPE / sizeof SHIP_SHAPE[0])

SDL_FRect r;
SDL_Color background = {0, 0, 0, 255};
SDL_Color sunColor = {255, 255, 0, 255};
SDL_Color grey = {100, 100, 100, 255};
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

static void clearTexture(SDL_Texture *tex, SDL_Color *color) {
    void *pixels;
    int pitch;
    if (SDL_LockTexture(tex, NULL, &pixels, &pitch) == 0) {
        for (int i = 0; i < TEX_SIZE; i++) {
            Uint32 *dst = (Uint32 *)((Uint8 *)pixels + i * pitch);
            for (int j = 0; j < TEX_SIZE; j++) {
                // logDebug("[%d][%d] %d\n", i, j, *dst);
                *dst++ = ((color->r << 16) | (color->g << 8) | (color->b))
                             << 8 |
                         (color->a);
            }
        }

        SDL_UnlockTexture(tex);
    } else
        logDebug(
            "[Clear Texture] Failed to lock texture: %s\n", SDL_GetError());
}

static void
drawCircle(Body body, void *pixels, int pitch, StelarObjectModel model) {
    int ALPHA = 255;
    for (int fill = 0; fill < model.r; fill++)
        for (float t = 0.0; t < 2 * 3.142; t += 1.0 / model.r) {
            int x = body.pos.x;
            int y = body.pos.y;
            x += fill * cos(t);
            y += fill * sin(t);

            if (x < TEX_SIZE && x > 0 && y < TEX_SIZE && y > 0) {
                Uint32 *dst = (Uint32 *)((Uint8 *)pixels + y * pitch);
                dst += x;
                *dst = ((((uint32_t)model.color.x) << 16) |
                        (((uint32_t)model.color.y) << 8) |
                        ((uint32_t)model.color.z))
                           << 8 |
                       (ALPHA);
            }
        }
}

static RenderTile generateTexture(Allocator *allocator, int x, int y) {
    // SDL_Color red = {255, 0, 0, 255};
    // SDL_Color green = {0, 255, 0, 255};
    // SDL_Color blue = {0, 0, 255, 255};
    // SDL_Color white = {255, 255, 255, 255};

    AllocatorPtr rect_ptr = allocator_alloc(allocator, sizeof(SDL_FRect));
    SDL_FRect *rect = rect_ptr.ptr;
    SDL_Texture *texture = SDL_CreateTexture(
        renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING,
        TEX_SIZE, TEX_SIZE);
    if (texture == NULL) {
        logDebug(
            "[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        RenderTile result = {.rect = NULL, .texture = NULL};
        return result;
    }
    if (SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
        logDebug(
            "[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        RenderTile result = {.rect = NULL, .texture = NULL};
        return result;
    }
    RenderTile result = {.rect = rect, .texture = texture};
    return result;
}

static void renderTile(StarSystem *sSystem, RenderTile *renderTile) {
    if (sSystem->starSize != 0) {
        void *pixels;
        int pitch;
        if (SDL_LockTexture(renderTile->texture, NULL, &pixels, &pitch) == 0) {
            drawCircle(sSystem->sunBody, pixels, pitch, sSystem->sunModel);
            for (int i = 0; i < sSystem->planetCount; i++) {
                drawCircle(
                    sSystem->planets[i]->body, pixels, pitch,
                    sSystem->planets[i]->model);
            }
            SDL_UnlockTexture(renderTile->texture);
        } else
            logDebug(
                "[renderTile][%d][%d] Failed to lock texture: %s\n",
                sSystem->posOnMap.x, sSystem->posOnMap.y, SDL_GetError());
    }
}

static void renderTiles(
    StarSystem **systems,
    RenderTile **renderTiles,
    int arrMax,
    SDL_Renderer *renderer) {
    SDL_Color clear = {0, 0, 0, 0};
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            RenderTile *t = &renderTiles[x][y];

            if (!t->visible) continue;

            clearTexture(t->texture, &clear);
            renderTile(&systems[t->sector.x][t->sector.y], t);
            SDL_RenderCopyF(renderer, t->texture, NULL, t->rect);
        }
}

static void
renderOutline(RenderTile **renderTiles, int arrMax, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, SDL_ALPHA_OPAQUE);
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            RenderTile *t = &renderTiles[x][y];
            if (!t->visible) continue;
            SDL_RenderDrawRectF(renderer, t->rect);
        }
}

#if 0
static void renderMap(int *map, SDL_Renderer *renderer) {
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
#endif

static vec2d worldToScreen(const Camera *cam, ivec2d sector, vec2d sectorPos) {
    vec2d result = {0};
    ivec2d sectorDiff = ivecSubstract(sector, cam->sector);
    vec2d sectorPosDiff = vecSubstract(sectorPos, cam->sectorPos);

    result.x = (sectorDiff.x * TEX_SIZE + sectorPosDiff.x) * cam->zoom +
               SCREEN_WIDTH / 2.0;
    result.y = (sectorDiff.y * TEX_SIZE + sectorPosDiff.y) * cam->zoom +
               SCREEN_HEIGHT / 2.0;

    return result;
}

static bool isSectorInWorld(ivec2d sector) {
    return sector.x >= 0 && sector.x < WORLD_W && sector.y >= 0 &&
           sector.y < WORLD_H;
}

static void updateTilePos(Camera *cam) {
    int half = cam->arrMax / 2;
    const vec2d tileTopLeft = {0.0, 0.0};
    const vec2d tileBottomRight = {TEX_SIZE, TEX_SIZE};

    for (int x = 0; x < cam->arrMax; x++) {
        for (int y = 0; y < cam->arrMax; y++) {
            RenderTile *tile = &cam->renderTiles[x][y];

            ivec2d sector = {
                .x = cam->sector.x + x - half, .y = cam->sector.y + y - half};

            tile->sector = sector;
            tile->visible = isSectorInWorld(sector);

            vec2d a = worldToScreen(cam, sector, tileTopLeft);
            vec2d b = worldToScreen(cam, sector, tileBottomRight);

            tile->rect->x = (float)a.x;
            tile->rect->y = (float)a.y;
            tile->rect->w = (float)(b.x - a.x);
            tile->rect->h = (float)(b.y - a.y);
        }
    }
}

static void
renderShip(SDL_Renderer *renderer, Ship *ship, ShipModel *model, Camera *cam) {
    vec2d *vel = &ship->body.vel;

    if (vel->x * vel->x + vel->y * vel->y > 1e-6)
        model->angle = (float)atan2(vel->y, vel->x);

    vec2d centre =
        worldToScreen(cam, ship->sector, ship->body.pos); // = screen centre

    SDL_FPoint pts[SHIP_VERTS];
    for (int i = 0; i < SHIP_VERTS; i++) {
        // scale
        vec2d np = scalePoint(SHIP_SHAPE[i], model->size);
        // rotate
        np = rotatePoint(np, model->angle);
        // apply zoom
        np = scalePoint(np, cam->zoom);
        // local to world
        np = vecAdd(centre, np);

        pts[i].x = (float)np.x;
        pts[i].y = (float)np.y;
    }

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDrawLinesF(renderer, pts, SHIP_VERTS);
}

void cleanup_video(void) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int init_video(char *title) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        logDebug("Error initializing SDL! %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        0);
    if (!window) {
        logDebug("Error creating window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    Uint32 renderFlags = SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC;
    renderer = SDL_CreateRenderer(window, -1, renderFlags);
    if (!renderer) {
        logDebug("Error creating renderer: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    if (SDL_RenderSetVSync(renderer, 1)) {
        logDebug("Error creating renderer:: Could not set vsync");
        return 1;
    }

    return 0;
}

int initRenderTiles(Allocator *allocator, RenderTile **renderTiles) {
    // Initialize render tiles positions
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            renderTiles[x][y] = generateTexture(allocator, x, y);
        }
    }
    return 0;
}

void initShipModel(ShipModel *model) {
    model->size = 100.0;
    model->angle = 0.0;
}

void cameraFollow(const Ship *player, Camera *camera) {
    camera->sector.x = player->sector.x;
    camera->sector.y = player->sector.y;

    camera->sectorPos.x = player->sectorPos.x;
    camera->sectorPos.y = player->sectorPos.y;
}

static void drawCross(double x, double y, double size) {
    SDL_RenderDrawLine(renderer, x - size, y, x + size, y);
    SDL_RenderDrawLine(renderer, x, y - size, x, y + size);
}

void render(StarSystem **systems, Camera *cam, Ship *player, ShipModel *model) {
    // Clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // updateShipAngle(player, model);
    updateTilePos(cam);

    renderTiles(systems, cam->renderTiles, cam->arrMax, renderer);

    renderOutline(cam->renderTiles, cam->arrMax, renderer);

    // Render Player
    renderShip(renderer, player, model, cam);

    SDL_SetRenderDrawColor(renderer, 255, 10, 10, 100);
    vec2d cameraPoint = worldToScreen(cam, cam->sector, cam->sectorPos);
    drawCross(cameraPoint.x, cameraPoint.y, 7.0);
    // Render buffer
    SDL_RenderPresent(renderer);
}
