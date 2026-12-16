#include "include/ProcSpace.h"
#include "SDL2/SDL_timer.h"
#include "include/gamelog.h"
#include "include/logger.h"
#include <stdio.h>

char *title = "Procedural Space";
uint32_t lastTick, currentTick;
ship player;
int *map;
starSystem **systems;
int frameCounter = 0;
int refreshRate = DEFAULT_REFRESH_RATE;

typedef struct {
    bool done;
    uint64_t freq;
    uint64_t prev;
    double accumulator;
    Allocator *allocator;
} args;

void loop(args *a);
void initPlayer(ship *player);

size_t TOTAL_MEM = 1024 * 1024 * 42;

Camera camera = {.arrMax = STAR_MAP_SIZE, .zoom = 0.1f};
ShipModel shipModel;
Input input = {0};
SDL_DisplayMode displayMode = {0};

int main(void) {
    // Initialize Video
    if (init_video(title)) {
        logDebug("Could not initialize video!\n");
        return 1;
    }

    SDL_GetCurrentDisplayMode(0, &displayMode);
    if (displayMode.refresh_rate > 0) {
        refreshRate = displayMode.refresh_rate;
    }

    // Allocate main game structures
    Allocator allocator = allocator_init(TOTAL_MEM);
    AllocatorPtr systems_ptr = allocator_alloc(&allocator, sizeof(starSystem *) * STAR_MAP_SIZE);
    if (systems_ptr.size == 0) {
        logDebug("Could not allocate systems");
    }
    systems = systems_ptr.ptr;

    AllocatorPtr map_ptr = allocator_alloc(&allocator, sizeof(int) * TEX_SIZE * TEX_SIZE);
    if (map_ptr.size == 0) {
        logDebug("Could not allocate map\n");
    }
    map = map_ptr.ptr;

    AllocatorPtr render_tiles_ptr =
        allocator_alloc(&allocator, sizeof(RenderTile *) * STAR_MAP_SIZE);

    camera.renderTiles = render_tiles_ptr.ptr;

    for (int i = 0; i < STAR_MAP_SIZE; i++) {
        AllocatorPtr ptr = allocator_alloc(&allocator, sizeof(starSystem) * STAR_MAP_SIZE);
        AllocatorPtr tile_ptr = allocator_alloc(&allocator, sizeof(RenderTile) * STAR_MAP_SIZE);
        if (ptr.size == 0 || tile_ptr.size == 0) {
            logDebug("Could not allocate system no. %i\n", i);
        }
        systems[i] = ptr.ptr;
        camera.renderTiles[i] = tile_ptr.ptr;
    }

    // Generate "galaxy" map from nState seed
    generateMap(map);

    logDebug("%i\n", *map);

    // Save map to file
    char *path = "map.txt";
    FILE *fp = fopen(path, "w");

    if (fp == NULL) {
        logDebug("Could not open generateMap.txt");
        return -1;
    }

    for (int i = 0; i < STAR_MAP_SIZE * STAR_MAP_SIZE; i++) {
        fprintf(fp, "%c ", map[i]);
    }

    fclose(fp);

    // Initialize systems
    generateSystems(&allocator, systems, map);

    initRenderTiles(&allocator, camera.renderTiles);
    initPlayer(&player);
    initShipModel(&allocator, &player, &shipModel);

    logDebug("initialization finished.\n");

    // Game loop args
    bool done = false;
    AllocatorPtr args_ptr = allocator_alloc(&allocator, sizeof(args));
    args *a = args_ptr.ptr;
    a->allocator = &allocator;
    a->done = done;
    // Time tracking
    a->freq = SDL_GetPerformanceFrequency();
    a->prev = SDL_GetPerformanceCounter();

    while (a->done == SDL_FALSE) {
        loop(a);
    }

    cleanup_video();
    allocator_destroy(&allocator);
    return 0;
}

void loop(args *a) {
    int refreshRate = displayMode.refresh_rate;
    double DT = 1.0 / (double)(refreshRate);
    SDL_Event event;

    // Time tracking
    uint64_t now = SDL_GetPerformanceCounter();

    double frameTime = (double)(now - a->prev) / (double)a->freq;

    if (frameTime > 0.25)
        frameTime = 0.25;

    logDebug("prev: %f, now: %f, frameTime: %f, acc: %f, refresh rate: %i\n",
             (double)a->prev / (double)a->freq, (double)now / (double)a->freq, frameTime,
             a->accumulator, refreshRate);

    a->prev = now;
    (a->accumulator) += frameTime;

    // Event polling
    const uint8_t *state = SDL_GetKeyboardState(NULL);

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            a->done = true;
    }

    // Keyboard scanning
    input.up = state[SDL_SCANCODE_UP];
    input.down = state[SDL_SCANCODE_DOWN];
    input.left = state[SDL_SCANCODE_LEFT];
    input.right = state[SDL_SCANCODE_RIGHT];
    input.quit = state[SDL_SCANCODE_ESCAPE];

    if (input.quit) {
        a->done = true;
    }

    while (a->accumulator >= DT) {
        double delta = DT * 0.01;
        // Update
        updateControls(&player, &input, delta, TEX_SIZE);
        update(delta, systems, &player);
        (a->accumulator) -= DT;
    }

    // Render
    render(systems, &camera, &player, &shipModel);

    // Logging
    frameCounter++;
    if (frameCounter == refreshRate) {
        printLog(&camera, &player, systems, a->allocator);
        frameCounter = 0;
    }
}

void initPlayer(ship *player) {
    player->pos.x = TEX_SIZE / 2.0f;
    player->pos.y = TEX_SIZE / 2.0f;
    player->acc.x = 1.0f;
    player->acc.y = 1.0f;
    player->dir = 0.0f;
    player->sector.x = 0;
    player->sector.y = 0;
}
