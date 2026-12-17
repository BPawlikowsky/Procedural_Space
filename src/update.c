#include "include/update.h"
#include "include/utils.h"

void updateTileCirclesPos(starSystem **systems, double delta) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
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
    c->vel.x += c->acc.x * delta;
    c->vel.y += c->acc.y * delta;
    c->pos.x += c->vel.x * delta;
    c->pos.y += c->vel.y * delta;

    c->acc.x = 0.0;
    c->acc.y = 0.0;
}

void updateControls(ship *player, const Input *input, float delta, int tileSize) {
    int accel = 120;
    float k = 0.6f;
    double velMag = vecMagnatudeGet(player->vel);

    if (input->up && velMag < nTopSpeed) {
        player->acc.y -= accel;
    } else if (input->down && velMag < nTopSpeed) {
        player->acc.y += accel;
    } else if (input->left && velMag < nTopSpeed) {
        player->acc.x -= accel;
    } else if (input->right && velMag < nTopSpeed) {
        player->acc.x += accel;
    }
    player->vel.x += player->acc.x * delta;
    player->vel.y += player->acc.y * delta;

    player->pos.x += player->vel.x * delta;
    player->pos.y += player->vel.y * delta;

    if (player->vel.x != 0 || player->vel.y != 0) {
        float dump = expf(-k * delta);
        player->vel.x *= dump;
        player->vel.y *= dump;
    }

    int lastSectorXIndex = WORLD_W - 1;
    int lastSectorYIndex = WORLD_H - 1;

    // Edge check
    if (player->pos.x < 0.0f) {
        bool isSectorXZero = player->sector.x == 0;
        player->sector.x = isSectorXZero ? 0 : player->sector.x - 1;
        player->pos.x = isSectorXZero ? 0 : tileSize - fabsf(player->pos.x);
        if (isSectorXZero)
            player->vel.x = 0.0f;
    }
    if (player->pos.y < 0.0f) {
        bool isSectorYZero = player->sector.y == 0;
        player->sector.y = isSectorYZero ? 0 : player->sector.y - 1;
        player->pos.y = isSectorYZero ? 0 : tileSize - fabsf(player->pos.y);
        if (isSectorYZero)
            player->vel.y = 0.0f;
    }
    if (player->pos.x > tileSize) {
        bool isSectorOutOfBounds = player->sector.x == lastSectorXIndex;
        player->sector.x = isSectorOutOfBounds ? lastSectorXIndex : player->sector.x + 1;
        player->pos.x = isSectorOutOfBounds ? tileSize : player->pos.x - tileSize;
        if (isSectorOutOfBounds)
            player->vel.x = 0.0f;
    }
    if (player->pos.y > tileSize) {
        bool isSectorOutOfBounds = player->sector.y == lastSectorYIndex;
        player->sector.y = isSectorOutOfBounds ? lastSectorYIndex : player->sector.y + 1;
        player->pos.y = isSectorOutOfBounds ? tileSize : player->pos.y - tileSize;
        if (isSectorOutOfBounds)
            player->vel.y = 0.0f;
    }

    player->acc.x = 0;
    player->acc.y = 0;
}
void updatePlayerGrav(ship *player, starSystem **systems, double delta) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            const starSystem *system = &systems[x][y];
            if (system->starSize != 0) {
                circle c;
                c.pos.x = player->pos.x - (system->posOnMap.x * TEX_SIZE);
                c.pos.y = player->pos.y - (system->posOnMap.y * TEX_SIZE);
                c.acc.x = c.acc.y = c.vel.x = c.vel.y = 0;
                c.mass = 10;
                circle *cp = &c;
                gravity(cp, system->sun);
                player->acc.x += c.acc.x * 0.1;
                player->acc.y += c.acc.y * 0.1;
                player->vel.x += player->acc.x;
                player->vel.y += player->acc.y;
                for (int p = 0; p < system->planetCount; p++) {
                    c.pos.x = player->pos.x - (system->posOnMap.x * TEX_SIZE);
                    c.pos.y = player->pos.y - (system->posOnMap.y * TEX_SIZE);
                    c.acc.x = c.acc.y = c.vel.x = c.vel.y = 0;
                    c.mass = 10;
                    cp = &c;
                    gravity(cp, system->planets[p]->c);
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

void update(double delta, starSystem **systems, ship *player) {
    // updatePlayerGrav(player, systems, delta);

    updateTileCirclesPos(systems, delta);
}
