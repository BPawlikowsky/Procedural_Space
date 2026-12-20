#include "include/render.h"
#include "include/logger.h"

SDL_Rect r;
SDL_Color background = {0, 0, 0, 255};
SDL_Color sunColor = {255, 255, 0, 255};
SDL_Color grey = {100, 100, 100, 255};
SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;

int init_video(char *title) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        logDebug("Error initializing SDL! %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                              SCREEN_HEIGHT, 0);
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

RenderTile generateTexture(Allocator *allocator, int x, int y) {
    // SDL_Color red = {255, 0, 0, 255};
    // SDL_Color green = {0, 255, 0, 255};
    // SDL_Color blue = {0, 0, 255, 255};
    // SDL_Color white = {255, 255, 255, 255};

    AllocatorPtr rect_ptr = allocator_alloc(allocator, sizeof(SDL_Rect));
    SDL_FRect *rect = rect_ptr.ptr;
    SDL_Texture *texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA8888,
                                             SDL_TEXTUREACCESS_STREAMING, TEX_SIZE, TEX_SIZE);
    if (texture == NULL) {
        logDebug("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        RenderTile result = {.rect = NULL, .texture = NULL};
        return result;
    }
    if (SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND)) {
        logDebug("[%d][%d] Failed to create texture: %s\n", x, y, SDL_GetError());
        RenderTile result = {.rect = NULL, .texture = NULL};
        return result;
    }
    RenderTile result = {.rect = rect, .texture = texture};
    return result;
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

void initShipModel(Allocator *allocator, Ship *ship, ShipModel *model) {
    ship->shipSize = 5.0f;

    AllocatorPtr points_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
    model->points = points_ptr.ptr;
    AllocatorPtr pointsd_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint *) * 6);
    model->pointsd = pointsd_ptr.ptr;

    for (int i = 0; i < 6; i++) {
        AllocatorPtr point_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
        model->points[i] = point_ptr.ptr;
        AllocatorPtr pointd_ptr = allocator_alloc(allocator, sizeof(SDL_FPoint));
        model->pointsd[i] = pointd_ptr.ptr;
    }

    float x = ship->body.pos.x;
    float y = ship->body.pos.y;

    model->points[0]->x = x + (ship->shipSize);
    model->points[0]->y = y;
    model->points[1]->x = x - (ship->shipSize * 0.5f);
    model->points[1]->y = y + (ship->shipSize * 0.5f);
    model->points[2]->x = x - (ship->shipSize * 0.5f);
    model->points[2]->y = y + (ship->shipSize * 0.5f);
    model->points[3]->x = x - (ship->shipSize * 0.5f);
    model->points[3]->y = y - (ship->shipSize * 0.5f);
    model->points[4]->x = x - (ship->shipSize * 0.5f);
    model->points[4]->y = y - (ship->shipSize * 0.5f);
    model->points[5]->x = x + (ship->shipSize);
    model->points[5]->y = y;
    for (int i = 0; i < 6; i++) {
        model->pointsd[i]->x = model->points[i]->x;
        model->pointsd[i]->y = model->points[i]->y;
    }
}

void renderTiles(StarSystem **systems, RenderTile **renderTiles, int arrMax,
                 SDL_Renderer *renderer) {
    SDL_Color clear = {0, 0, 0, 0};
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            RenderTile *t = &renderTiles[x][y];

            if (!t->visible)
                continue;

            clearTexture(t->texture, &clear);
            renderTile(&systems[t->sector.x][t->sector.y], t);
            SDL_RenderCopyF(renderer, t->texture, NULL, t->rect);
        }
}

void renderOutline(RenderTile **renderTiles, int arrMax, SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 20, 20, 20, SDL_ALPHA_OPAQUE);
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            RenderTile *t = &renderTiles[x][y];
            if (!t->visible)
                continue;
            SDL_RenderDrawRectF(renderer, t->rect);
        }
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

void renderTile(StarSystem *sSystem, RenderTile *renderTile) {
    if (sSystem->starSize != 0) {
        void *pixels;
        int pitch;
        if (SDL_LockTexture(renderTile->texture, NULL, &pixels, &pitch) == 0) {
            drawCircle(sSystem->sunBody, pixels, pitch, sSystem->sunModel);
            for (int i = 0; i < sSystem->planetCount; i++) {
                drawCircle(sSystem->planets[i]->body, pixels, pitch, sSystem->planets[i]->model);
            }
            SDL_UnlockTexture(renderTile->texture);
        } else
            logDebug("[renderTile][%d][%d] Failed to lock texture: %s\n", sSystem->posOnMap.x,
                     sSystem->posOnMap.y, SDL_GetError());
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
                // logDebug("[%d][%d] %d\n", i, j, *dst);
                *dst++ = ((color->r << 16) | (color->g << 8) | (color->b)) << 8 | (color->a);
            }
        }

        SDL_UnlockTexture(tex);
    } else
        logDebug("[Clear Texture] Failed to lock texture: %s\n", SDL_GetError());
}

void drawCircle(Body body, void *pixels, int pitch, StelarObjectModel model) {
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
                *dst = ((((uint32_t)model.color.x) << 16) | (((uint32_t)model.color.y) << 8) |
                        ((uint32_t)model.color.z))
                           << 8 |
                       (ALPHA);
            }
        }
}

void cleanup_video(void) {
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

static vec2d worldToScreen(const Camera *cam, ivec2d sector, vec2d sectorPos) {
    vec2d result = {0};
    ivec2d sectorDiff = ivecSubstract(sector, cam->sector);
    vec2d sectorPosDiff = vecSubstract(sectorPos, cam->sectorPos);

    result.x = (sectorDiff.x * TEX_SIZE + sectorPosDiff.x) * cam->zoom + SCREEN_WIDTH / 2.0;
    result.y = (sectorDiff.y * TEX_SIZE + sectorPosDiff.y) * cam->zoom + SCREEN_HEIGHT / 2.0;

    return result;
}

static bool isSectorInWorld(ivec2d sector) {
    return sector.x >= 0 && sector.x < WORLD_W && sector.y >= 0 && sector.y < WORLD_H;
}

void updateTilePos(Camera *cam) {
    int half = cam->arrMax / 2;
    const vec2d tileTopLeft = {0.0, 0.0};
    const vec2d tileBottomRight = {TEX_SIZE, TEX_SIZE};

    for (int x = 0; x < cam->arrMax; x++) {
        for (int y = 0; y < cam->arrMax; y++) {
            RenderTile *tile = &cam->renderTiles[x][y];

            ivec2d sector = {.x = cam->sector.x + x - half, .y = cam->sector.y + y - half};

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

void cameraFollow(const Ship *player, Camera *camera) {
    camera->sector.x = player->sector.x;
    camera->sector.y = player->sector.y;

    camera->sectorPos.x = player->sectorPos.x;
    camera->sectorPos.y = player->sectorPos.y;
}

void updateShipAngle(Ship *p, ShipModel *m) {
    fvec2d p1 = {m->points[0]->x, m->points[0]->y};
    fvec2d p2 = {m->points[0]->x + p->body.vel.x, m->points[0]->y + p->body.vel.y};
    static double lastang;

    double angle = atan2(p2.x - p1.x, p1.y - p2.y);
    bool cw = true;
    if (angle < lastang) {
        cw = SDL_FALSE;
    }
    lastang = angle;

    p1 = fvecNormalize(p1);
    p2 = fvecNormalize(p2);
    double dp = fDotProduct(p1, p2);
    angle = acos(dp);

    for (int i = 0; i < 6; i++) {
        float x = m->points[i]->x;
        float y = m->points[i]->y;
        float px = 0;
        float py = 0;
        if (cw) {
            px = (x * cos(angle)) - (y * sin(angle));
            py = (x * sin(angle)) + (y * cos(angle));
        } else {
            px = (x * cos(angle)) + (y * sin(angle));
            py = (x * -sin(angle)) + (y * cos(angle));
        }

        int danger = 100;
        if (px < danger && py < danger && px > -danger && py > -danger) {
            m->points[i]->x = px;
            m->pointsd[i]->x = px + (int)(SCREEN_WIDTH / 2);
            m->points[i]->y = py;
            m->pointsd[i]->y = py + (int)(SCREEN_HEIGHT / 2);
        } else {
            px = m->points[i]->x;
            m->pointsd[i]->x = px + (int)(SCREEN_WIDTH / 2);
            py = m->points[i]->y;
            m->pointsd[i]->y = py + (int)(SCREEN_HEIGHT / 2);
        }
    }
}

void render(StarSystem **systems, Camera *cam, Ship *player, ShipModel *model) {
    // Clear screen
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // updateShipAngle(player, model);
    updateTilePos(cam);
    updateSize(cam->arrMax, cam->renderTiles, cam->zoom);

    renderTiles(systems, cam->renderTiles, cam->arrMax, renderer);

    renderOutline(cam->renderTiles, cam->arrMax, renderer);

    // Render Player
    renderShip(renderer, model->pointsd);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawPoint(renderer, cam->position.x, cam->position.y);
    // Render buffer
    SDL_RenderPresent(renderer);
}
