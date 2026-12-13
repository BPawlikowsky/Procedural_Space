#include "include/logger.h"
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
}
