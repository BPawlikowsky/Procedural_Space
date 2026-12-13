#include "include/logger.h"

void printLog(Camera *cam, ship *ship, starSystem **system) {
    printf("Camera arrMax: %i | position: (%i, %i) | sector: (%i, "
           "%i) | zoom: %f\n",
           cam->arrMax, cam->position.x, cam->position.y, cam->sector.x, cam->sector.y, cam->zoom);
    printf("Ship acc: (%f, %f) | dir: %f | vel: (%f, %f) | pos: (%f, %f), sec: "
           "(%i, %i)\n",
           ship->acc.x, ship->acc.y, ship->dir, ship->vel.x, ship->vel.y, ship->pos.x, ship->pos.y,
           ship->sector.x, ship->sector.y);
    printf("posOnMap[0][0]=(%i,%i) [4][4]=(%i,%i)\n", system[0][0].posOnMap.x,
           system[0][0].posOnMap.y, system[STAR_MAP_SIZE - 1][STAR_MAP_SIZE - 1].posOnMap.x,
           system[STAR_MAP_SIZE - 1][STAR_MAP_SIZE - 1].posOnMap.y);
}
