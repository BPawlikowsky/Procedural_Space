#include "include/ProcSpace.h"
#include "include/logger.h"
#include <stdio.h>

char *title = "Procedural Space";
uint32_t lastTick, currentTick;
ship player;
int *map;
starSystem **systems;

typedef struct {
    bool done;
    int frames;
    double milis;
} args;

void loop(args *a);
void initPlayer(ship *player);

size_t TOTAL_MEM = 1024 * 1024 * 50;

Camera camera = {.arrMax = STAR_MAP_SIZE, .zoom = 0.1f};
ShipModel shipModel;
Input input = {.down = false, .left = false, .right = false, .quit = false};

int main(void) {
    Allocator allocator = allocator_init(TOTAL_MEM);
    AllocatorPtr systems_ptr = allocator_alloc(&allocator, sizeof(starSystem *) * STAR_MAP_SIZE);
    if (systems_ptr.size == 0) {
        printf("Could not allocate systems");
    }
    systems = systems_ptr.ptr;

    AllocatorPtr map_ptr = allocator_alloc(&allocator, sizeof(int) * TEX_SIZE * TEX_SIZE);
    if (map_ptr.size == 0) {
        printf("Could not allocate map\n");
    }
    map = map_ptr.ptr;

    AllocatorPtr render_tiles_ptr =
        allocator_alloc(&allocator, sizeof(RenderTile *) * STAR_MAP_SIZE);

    camera.renderTiles = render_tiles_ptr.ptr;

    for (int i = 0; i < STAR_MAP_SIZE; i++) {
        AllocatorPtr ptr = allocator_alloc(&allocator, sizeof(starSystem) * STAR_MAP_SIZE);
        AllocatorPtr tile_ptr = allocator_alloc(&allocator, sizeof(RenderTile) * STAR_MAP_SIZE);
        if (ptr.size == 0 || tile_ptr.size == 0) {
            printf("Could not allocate system no. %i\n", i);
        }
        systems[i] = ptr.ptr;
        camera.renderTiles[i] = tile_ptr.ptr;
    }

    // Init Video
    if (init_video(title)) {
        printf("Could not initialize video!\n");
        return 1;
    }

    printf("%i\n", *map);

    // Generate "galaxy" map from nState seed
    generateMap(map);

    char *path = "map.txt";
    FILE *fp = fopen(path, "w");

    if (fp == NULL) {
        printf("Could not open generateMap.txt");
        return -1;
    }

    for (int i = 0; i < STAR_MAP_SIZE * STAR_MAP_SIZE; i++) {
        fprintf(fp, "%c ", map[i]);
    }

    fclose(fp);

    generateSystems(&allocator, systems, map);

    // Time tracking
    currentTick = lastTick = SDL_GetTicks();
    int frames = 0;
    double milis = 0.0f;

    initRenderTiles(&allocator, camera.renderTiles);
    initPlayer(&player);
    initShipModel(&allocator, &player, &shipModel);

    printf("initialization finished.\n");

    SDL_bool done = SDL_FALSE;
    AllocatorPtr args_ptr = allocator_alloc(&allocator, sizeof(args));
    args *a = args_ptr.ptr;
    a->done = done;
    a->frames = frames;
    a->milis = milis;

    while (a->done == SDL_FALSE) {
        loop(a);
    }

    cleanup_video();
    allocator_destroy(&allocator);
    return 0;
}

void loop(args *a) {
    SDL_Event event;

    double delta;
    delta = (double)((currentTick - lastTick) * 0.00001f);

    lastTick = currentTick;

    const Uint8 *state = SDL_GetKeyboardState(NULL);

    if (state[SDL_SCANCODE_UP]) {
        input.up = true;
    } else if (state[SDL_SCANCODE_DOWN]) {
        input.down = true;
    } else if (state[SDL_SCANCODE_LEFT]) {
        input.left = true;
    } else if (state[SDL_SCANCODE_RIGHT]) {
        input.right = true;
    } else if (state[SDL_SCANCODE_ESCAPE]) {
        input.quit = true;
    }

    if (input.quit) {
        a->done = true;
    }

    // Event polling
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            a->done = true;
    }

    updateControls(&player, &input, delta, TEX_SIZE);
    update(delta, systems, &player, &camera);
    if (a->frames % 2 == 0) {
        render(systems, &camera, &player, &shipModel);
    }

    // Time tracking
    currentTick = SDL_GetTicks();
    (a->milis) += delta * 100;
    (a->frames)++;
    if (a->milis >= 1.0f) {
        printf("done: %d, frames: %d, milis: %f\n", a->done, a->frames, a->milis);
        printLog(&camera, &player, systems);
        a->milis = 0.0f;
        a->frames = 0;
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
