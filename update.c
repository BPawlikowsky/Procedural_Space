#include "include/update.h"

void updateTileCirclesPos(starSystem **systems, double delta, int arrMax) {
    for (int x = 0; x < arrMax; x++) {
        for (int y = 0; y < arrMax; y++) {
            if (systems[x][y].starSize != 0) {
                for (int p = 0; p < systems[x][y].planetCount; p++) {
                    circle *c = &(systems[x][y].planets[p]->c);
                    updateCircle(c, delta, systems[x][y].sun);
                }
            }
        }
    }
}

void updateCircle(circle *c, double delta, circle sun) {
    gravity(c, sun);
    updateVelocity(c, delta);
}

void updateVelocity(circle *c, double delta) {
    c->vel.x += c->acc.x;
    c->vel.y += c->acc.y;
    c->pos.x += c->vel.x * delta;
    c->pos.y += c->vel.y * delta;
    c->acc.x = 0.0f;
    c->acc.y = 0.0f;
}

int updateTPos(Camera *cam, starSystem **systems) {
    int pX = (int)(cam->position.x / TEX_SIZE);
    int pY = (int)(cam->position.y / TEX_SIZE);
    if (cam->position.x != pX || cam->position.y != pY) {

        if (cam->position.x < pX)
            shiftTilesLeft(cam->position, systems, cam->arrMax);
        if (cam->position.x > pX)
            shiftTilesRight(cam->position, systems, cam->arrMax);
        if (cam->position.y < pY)
            shiftTilesUp(cam->position, systems, cam->arrMax);
        if (cam->position.y > pY)
            shiftTilesDown(cam->position, systems, cam->arrMax);

        cam->position.x = (int)(cam->position.x / TEX_SIZE);
        cam->position.y = (int)(cam->position.y / TEX_SIZE);
        return 1;
    }
    return 0;
}

void updateControls(ship *player, const Input *input, float delta, int tileSize) {
    int accel = 200;
    float velMag = fvecMagnatudeGet(player->vel);

    if (input->up && velMag < nTopSpeed) {
        player->acc.y -= accel;
    } else if (input->down && velMag < nTopSpeed) {
        player->acc.y += accel;
    } else if (input->left && velMag < nTopSpeed) {
        player->acc.x -= accel;
    } else if (input->right && velMag < nTopSpeed) {
        player->acc.x += accel;
    } else if (player->vel.x != 0 || player->vel.y != 0) {
        player->acc.x -= floorf(player->vel.x * 0.01);
        player->acc.y -= floorf(player->vel.y * 0.01);
    }

    player->vel.x += player->acc.x;
    player->vel.y += player->acc.y;

    player->pos.x += player->vel.x * delta;
    player->pos.y += player->vel.y * delta;

    // Edge check
    if (player->pos.x < 0.0f) {
        SDL_bool isSectorXZero = player->sector.x == 0;
        player->sector.x = isSectorXZero ? 0 : player->sector.x - 1;
        player->pos.x = isSectorXZero ? 0 : tileSize;
    }
    if (player->pos.y < 0.0f) {
        SDL_bool isSectorYZero = player->sector.y == 0;
        player->sector.y = isSectorYZero ? 0 : player->sector.y - 1;
        player->pos.y = isSectorYZero ? 0 : tileSize;
    }
    if (player->pos.x > tileSize) {
        SDL_bool isSectorOutOfBounds = player->sector.x == STAR_MAP_SIZE - 1;
        player->sector.x = isSectorOutOfBounds ? STAR_MAP_SIZE : player->sector.x + 1;
        player->pos.x = isSectorOutOfBounds ? STAR_MAP_SIZE : 0;
    }
    if (player->pos.y > tileSize) {
        SDL_bool isSectorOutOfBounds = player->sector.y == STAR_MAP_SIZE - 1;
        player->sector.y = isSectorOutOfBounds ? STAR_MAP_SIZE : player->sector.y + 1;
        player->pos.y = isSectorOutOfBounds ? STAR_MAP_SIZE : 0;
    }

    player->acc.x = 0;
    player->acc.y = 0;
}

void shiftTilesLeft(ivec2d tPos, starSystem **systems, int arrMax) {
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            if (x == arrMax - 1) {
                ivec2d tTemp = tPos;
                int arrMin = 0;
                int arrHalf = (int)((arrMax - 1) / 2);
                int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
                int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
                tTemp.x += tempx + 1;
                tTemp.y += tempy;
                systems[x][y].posOnMap = tTemp;

            } else {
                systems[x][y] = systems[x + 1][y];
            }
        }
}

void shiftTilesRight(ivec2d tPos, starSystem **systems, int arrMax) {
    for (int x = arrMax - 1; x >= 0; x--)
        for (int y = arrMax - 1; y >= 0; y--) {
            if (x == 0) {
                ivec2d tTemp = tPos;
                int arrMin = 0;
                int arrHalf = (int)((arrMax - 1) / 2);
                int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
                int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
                tTemp.x += tempx - 1;
                tTemp.y += tempy;
                systems[x][y].posOnMap = tTemp;
            } else {
                systems[x][y] = systems[x - 1][y];
            }
        }
}

void shiftTilesUp(ivec2d tPos, starSystem **systems, int arrMax) {
    for (int x = 0; x < arrMax; x++)
        for (int y = 0; y < arrMax; y++) {
            if (y == arrMax - 1) {
                ivec2d tTemp = tPos;
                int arrMin = 0;
                int arrHalf = (int)((arrMax - 1) / 2);
                int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
                int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
                tTemp.x += tempx;
                tTemp.y += tempy + 1;
                systems[x][y].posOnMap = tTemp;
            } else {
                systems[x][y] = systems[x][y + 1];
            }
        }
}

void shiftTilesDown(ivec2d tPos, starSystem **systems, int arrMax) {
    for (int x = arrMax - 1; x >= 0; x--)
        for (int y = arrMax - 1; y >= 0; y--) {
            if (y == 0) {
                ivec2d tTemp = tPos;
                int arrMin = 0;
                int arrHalf = (int)((arrMax - 1) / 2);
                int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
                int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
                tTemp.x += tempx;
                tTemp.y += tempy - 1;
                systems[x][y].posOnMap = tTemp;
            } else {
                systems[x][y] = systems[x][y - 1];
            }
        }
}

void updatePlayerGrav(ship *player, starSystem **systems, int arrMax, double delta) {
    for (int x = 0; x < arrMax; x++) {
        for (int y = 0; y < arrMax; y++) {
            if (systems[x][y].starSize != 0) {
                circle c;
                c.pos.x = player->pos.x - (systems[x][y].posOnMap.x * TEX_SIZE);
                c.pos.y = player->pos.y - (systems[x][y].posOnMap.y * TEX_SIZE);
                c.acc.x = c.acc.y = c.vel.x = c.vel.y = 0;
                c.mass = 10;
                circle *cp = &c;
                gravity(cp, systems[x][y].sun);
                player->acc.x += c.acc.x * 0.1;
                player->acc.y += c.acc.y * 0.1;
                player->vel.x += player->acc.x;
                player->vel.y += player->acc.y;
                for (int p = 0; p < systems[x][y].planetCount; p++) {
                    c.pos.x = player->pos.x - (systems[x][y].posOnMap.x * TEX_SIZE);
                    c.pos.y = player->pos.y - (systems[x][y].posOnMap.y * TEX_SIZE);
                    c.acc.x = c.acc.y = c.vel.x = c.vel.y = 0;
                    c.mass = 10;
                    cp = &c;
                    gravity(cp, systems[x][y].planets[p]->c);
                    player->acc.x += c.acc.x;
                    player->acc.y += c.acc.y;
                    player->vel.x += player->acc.x;
                    player->vel.y += player->acc.y;
                }
            }
        }
    }
    player->pos.x += player->vel.x * delta;
    player->pos.y += player->vel.y * delta;
}

void updateSystems(ivec2d tPos, starSystem **systems, int arrMax) {
    int arrMin = 0;
    int arrHalf = (int)((arrMax - 1) / 2);
    for (int x = 0; x < arrMax; x++) {
        for (int y = 0; y < arrMax; y++) {
            ivec2d vTemp = tPos;

            int tempx = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, x);
            int tempy = intRange(arrMin, arrMax - 1, -arrHalf, arrHalf, y);
            vTemp.x += tempx;
            vTemp.y += tempy;
            systems[x][y].posOnMap = vTemp;
        }
    }
}

void update(double delta, starSystem **systems, ship *player, Camera *cam) {
    // updatePlayerGrav(player, systems, cam->arrMax, delta);

    updateTPos(cam, systems);

    updateSystems(cam->position, systems, cam->arrMax);
    updateTileCirclesPos(systems, delta, cam->arrMax);
}
