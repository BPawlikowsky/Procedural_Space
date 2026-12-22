#include "include/gamelog.h"
#include "include/logger.h"

void printLog(
    const Camera *cam, const Ship *ship, StarSystem **system, const Args *a) {
    logDebug(
        "Camera arrMax: %i | position: (%f, %f) | sector: (%i, "
        "%i) | zoom: %.2f\n",
        cam->arrMax,
        cam->sectorPos.x,
        cam->sectorPos.y,
        cam->sector.x,
        cam->sector.y,
        cam->zoom);
    logDebug(
        "Ship acc: (%.2f, %.2f) | dir: %.2f | vel: (%.2f, %.2f) | pos: (%.2f, "
        "%.2f), sec: "
        "(%i, %i)\n",
        ship->body.acc.x,
        ship->body.acc.y,
        ship->dir,
        ship->body.vel.x,
        ship->body.vel.y,
        ship->sectorPos.x,
        ship->sectorPos.y,
        ship->sector.x,
        ship->sector.y);
    int lastSector = STAR_MAP_SIZE - 1;
    logDebug(
        "posOnMap[0][0]=(%i,%i) [%i][%i]=(%i,%i)\n",
        system[0][0].posOnMap.x,
        system[0][0].posOnMap.y,
        lastSector,
        lastSector,
        system[lastSector][lastSector].posOnMap.x,
        system[lastSector][lastSector].posOnMap.y);
    logDebug(
        "Allocator capacity: %zu, size: %zu, items: %zu\n",
        a->allocator->capacity, a->allocator->size, a->allocator->items_size);
    logDebug("Updates per second: %u\n", a->updatesCounter);
    logDebug(
        "Camera sector: (%i, %i) | pos: (%.2f, %.2f) | zoom: %.2f\n",
        cam->sector.x,
        cam->sector.y,
        cam->sectorPos.x,
        cam->sectorPos.y,
        cam->zoom);
}

void logSystemGrid(int arrMax, StarSystem ***systems) {
    for (int y = 0; y < arrMax; y++) {
        for (int x = 0; x < arrMax; x++) {
            printf("%c ", systems[x][y]->starType);
        }
        logDebug("\n");
    }
    logDebug("---------------------------------------------\n");
}
