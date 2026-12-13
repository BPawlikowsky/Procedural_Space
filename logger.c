#include "include/logger.h"
#include <stdarg.h>
#include <stdio.h>

void printLog(const Camera *cam, const ship *ship, starSystem **system,
              const Allocator *allocator) {
    printf("Camera arrMax: %i | position: (%i, %i) | sector: (%i, "
           "%i) | zoom: %f\n",
           cam->arrMax, cam->position.x, cam->position.y, cam->sector.x, cam->sector.y, cam->zoom);
    printf("Ship acc: (%f, %f) | dir: %f | vel: (%f, %f) | pos: (%f, %f), sec: "
           "(%i, %i)\n",
           ship->acc.x, ship->acc.y, ship->dir, ship->vel.x, ship->vel.y, ship->pos.x, ship->pos.y,
           ship->sector.x, ship->sector.y);
    int lastSector = STAR_MAP_SIZE - 1;
    printf("posOnMap[0][0]=(%i,%i) [%i][%i]=(%i,%i)\n", system[0][0].posOnMap.x,
           system[0][0].posOnMap.y, lastSector, lastSector,
           system[lastSector][lastSector].posOnMap.x, system[lastSector][lastSector].posOnMap.y);
    printf("allocator capacity: %zu, size: %zu, items: %zu\n", allocator->capacity, allocator->size,
           allocator->items_size);
}

__attribute__((format(printf, 1, 2))) void logDebug(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    vprintf(fmt, args);

    va_end(args);
}

void logSystemGrid(int arrMax, starSystem ***systems) {
    for (int y = 0; y < arrMax; y++) {
        for (int x = 0; x < arrMax; x++) {
            printf("%c ", systems[x][y]->starType);
        }
        printf("\n");
    }
    printf("---------------------------------------------");
}
