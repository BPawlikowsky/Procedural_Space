#include "include/update.h"
#include "include/utils.h"

void updateTileCirclesPos(StarSystem **systems, double delta) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            if (systems[x][y].starSize != 0) {
                StarSystem *system = &systems[x][y];
                for (int p = 0; p < system->planetCount; p++) {
                    Planet *planet = system->planets[p];
                    updateCircle(&(planet->body), delta, system->sunBody, system->sunModel);
                }
            }
        }
    }
}

void updateCircle(Body *body, double delta, Body sun, StelarObjectModel sunModel) {
    gravity(body, sun, sunModel);
    updateVelocity(body, delta);
}

void updateVelocity(Body *body, double delta) {
    body->vel.x += body->acc.x * delta;
    body->vel.y += body->acc.y * delta;
    body->pos.x += body->vel.x * delta;
    body->pos.y += body->vel.y * delta;

    body->acc.x = 0.0;
    body->acc.y = 0.0;
}

void updateControls(Ship *player, const Input *input, float delta, int tileSize) {
    int accel = 120;
    float k = 0.6f;
    double velMag = vecMagnatudeGet(player->body.vel);

    if (input->up && velMag < nTopSpeed) {
        player->body.acc.y -= accel;
    } else if (input->down && velMag < nTopSpeed) {
        player->body.acc.y += accel;
    } else if (input->left && velMag < nTopSpeed) {
        player->body.acc.x -= accel;
    } else if (input->right && velMag < nTopSpeed) {
        player->body.acc.x += accel;
    }
    player->body.vel.x += player->body.acc.x * delta;
    player->body.vel.y += player->body.acc.y * delta;

    player->body.pos.x += player->body.vel.x * delta;
    player->body.pos.y += player->body.vel.y * delta;

    if (player->body.vel.x != 0 || player->body.vel.y != 0) {
        float dump = expf(-k * delta);
        player->body.vel.x *= dump;
        player->body.vel.y *= dump;
    }

    int lastSectorXIndex = WORLD_W - 1;
    int lastSectorYIndex = WORLD_H - 1;

    player->sectorPos.x = player->body.pos.x;
    player->sectorPos.y = player->body.pos.y;

    // Edge check
    if (player->sectorPos.x < 0.0f) {
        bool isSectorXZero = player->sector.x == 0;
        player->sector.x = isSectorXZero ? 0 : player->sector.x - 1;
        player->sectorPos.x = isSectorXZero ? 0 : tileSize - fabsf(player->sectorPos.x);
        if (isSectorXZero)
            player->body.vel.x = 0.0f;
    }
    if (player->sectorPos.y < 0.0f) {
        bool isSectorYZero = player->sector.y == 0;
        player->sector.y = isSectorYZero ? 0 : player->sector.y - 1;
        player->sectorPos.y = isSectorYZero ? 0 : tileSize - fabsf(player->sectorPos.y);
        if (isSectorYZero)
            player->body.vel.y = 0.0f;
    }
    if (player->sectorPos.x > tileSize) {
        bool isSectorOutOfBounds = player->sector.x == lastSectorXIndex;
        player->sector.x = isSectorOutOfBounds ? lastSectorXIndex : player->sector.x + 1;
        player->sectorPos.x = isSectorOutOfBounds ? tileSize : player->sectorPos.x - tileSize;
        if (isSectorOutOfBounds)
            player->body.vel.x = 0.0f;
    }
    if (player->sectorPos.y > tileSize) {
        bool isSectorOutOfBounds = player->sector.y == lastSectorYIndex;
        player->sector.y = isSectorOutOfBounds ? lastSectorYIndex : player->sector.y + 1;
        player->sectorPos.y = isSectorOutOfBounds ? tileSize : player->sectorPos.y - tileSize;
        if (isSectorOutOfBounds)
            player->body.vel.y = 0.0f;
    }

    player->body.acc.x = 0;
    player->body.acc.y = 0;
}
void updatePlayerGrav(Ship *player, StarSystem **systems, double delta) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            const StarSystem *system = &systems[x][y];
            if (system->starSize != 0) {
                Body body;
                body.pos.x = player->body.pos.x - (system->posOnMap.x * TEX_SIZE);
                body.pos.y = player->body.pos.y - (system->posOnMap.y * TEX_SIZE);
                body.acc.x = body.acc.y = body.vel.x = body.vel.y = 0;
                body.mass = PLAYER_MASS;
                Body *cp = &body;
                updateCircle(cp, delta, system->sunBody, system->sunModel);
                for (int p = 0; p < system->planetCount; p++) {
                    body.pos.x = player->body.pos.x - (system->posOnMap.x * TEX_SIZE);
                    body.pos.y = player->body.pos.y - (system->posOnMap.y * TEX_SIZE);
                    body.acc.x = body.acc.y = body.vel.x = body.vel.y = 0;
                    body.mass = PLAYER_MASS;
                    cp = &body;
                    updateCircle(cp, delta, system->planets[p]->body, system->sunModel);
                }
            }
        }
    }
}

void update(double delta, StarSystem **systems, Ship *player) {
    // updatePlayerGrav(player, systems, delta);

    updateTileCirclesPos(systems, delta);
}
