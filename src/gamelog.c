#include "include/gamelog.h"
#include "include/logger.h"

void printLog(const Camera *cam, const ship *ship, starSystem **system, const args *a) {
    logDebug("Camera arrMax: %i | position: (%i, %i) | sector: (%i, "
             "%i) | zoom: %f\n",
             cam->arrMax, cam->position.x, cam->position.y, cam->sector.x, cam->sector.y,
             cam->zoom);
    logDebug("Ship acc: (%f, %f) | dir: %f | vel: (%f, %f) | pos: (%f, %f), sec: "
             "(%i, %i)\n",
             ship->acc.x, ship->acc.y, ship->dir, ship->vel.x, ship->vel.y, ship->pos.x,
             ship->pos.y, ship->sector.x, ship->sector.y);
    int lastSector = STAR_MAP_SIZE - 1;
    logDebug("posOnMap[0][0]=(%i,%i) [%i][%i]=(%i,%i)\n", system[0][0].posOnMap.x,
             system[0][0].posOnMap.y, lastSector, lastSector,
             system[lastSector][lastSector].posOnMap.x, system[lastSector][lastSector].posOnMap.y);
    logDebug("allocator capacity: %lu, size: %lu, items: %lu\n", a->allocator->capacity,
             a->allocator->size, a->allocator->items_size);
    logDebug("Updates per second: %i\n, ", a->updatesCounter);
}

void logSystemGrid(int arrMax, starSystem ***systems) {
    for (int y = 0; y < arrMax; y++) {
        for (int x = 0; x < arrMax; x++) {
            printf("%c ", systems[x][y]->starType);
        }
        logDebug("\n");
    }
    logDebug("---------------------------------------------\n");
}
