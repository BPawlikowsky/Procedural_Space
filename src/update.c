#include "include/update.h"
#include "include/config.h"
#include "include/utils.h"

static void integrateForce(Body *body, double delta) {
    body->vel.x += body->acc.x * delta;
    body->vel.y += body->acc.y * delta;

    body->pos.x += body->vel.x * delta;
    body->pos.y += body->vel.y * delta;

    body->acc.x = 0;
    body->acc.y = 0;
}

static void updateSystemsGravity(StarSystem **systems) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            if (systems[x][y].starSize != 0) {
                StarSystem *system = &systems[x][y];
                for (int p = 0; p < system->planetCount; p++) {
                    Planet *planet = system->planets[p];
                    gravity(&(planet->body), system->sunBody, system->sunModel);
                }
            }
        }
    }
}

static void integrateSystemsForces(StarSystem **systems, double delta) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            if (systems[x][y].starSize != 0) {
                StarSystem *system = &systems[x][y];
                for (int p = 0; p < system->planetCount; p++) {
                    Planet *planet = system->planets[p];
                    integrateForce(&(planet->body), delta);
                }
            }
        }
    }
}

static void applyThrust(Body *body, const Input *input) {
    int accel = 120;
    double velMag = vecMagnatudeGet(body->vel);

    if (velMag >= nTopSpeed) return;

    if (input->up) {
        body->acc.y -= accel;
    } else if (input->down) {
        body->acc.y += accel;
    } else if (input->left) {
        body->acc.x -= accel;
    } else if (input->right) {
        body->acc.x += accel;
    }
}

static void applyDragForce(Body *body) {
    float k = 0.6f;

    body->acc.x -= body->vel.x * k;
    body->acc.y -= body->vel.y * k;
}

static void applySectorMovement(Ship *player, int tileSize) {
    int lastSectorXIndex = WORLD_W - 1;
    int lastSectorYIndex = WORLD_H - 1;

    // Edge check
    if (player->body.pos.x < 0.0f) {
        bool isSectorXZero = player->sector.x == 0;
        player->sector.x = isSectorXZero ? 0 : player->sector.x - 1;
        player->body.pos.x =
            isSectorXZero ? 0 : tileSize - fabs(player->body.pos.x);
        if (isSectorXZero) player->body.vel.x = 0.0f;
    }
    if (player->body.pos.y < 0.0f) {
        bool isSectorYZero = player->sector.y == 0;
        player->sector.y = isSectorYZero ? 0 : player->sector.y - 1;
        player->body.pos.y =
            isSectorYZero ? 0 : tileSize - fabs(player->body.pos.y);
        if (isSectorYZero) player->body.vel.y = 0.0f;
    }
    if (player->body.pos.x > tileSize) {
        bool isSectorOutOfBounds = player->sector.x == lastSectorXIndex;
        player->sector.x =
            isSectorOutOfBounds ? lastSectorXIndex : player->sector.x + 1;
        player->body.pos.x =
            isSectorOutOfBounds ? tileSize : player->body.pos.x - tileSize;
        if (isSectorOutOfBounds) player->body.vel.x = 0.0f;
    }
    if (player->body.pos.y > tileSize) {
        bool isSectorOutOfBounds = player->sector.y == lastSectorYIndex;
        player->sector.y =
            isSectorOutOfBounds ? lastSectorYIndex : player->sector.y + 1;
        player->body.pos.y =
            isSectorOutOfBounds ? tileSize : player->body.pos.y - tileSize;
        if (isSectorOutOfBounds) player->body.vel.y = 0.0f;
    }

    player->sectorPos.x = player->body.pos.x;
    player->sectorPos.y = player->body.pos.y;
}

#if 0
static void updatePlayerGrav(Ship *player, StarSystem **systems) {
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
                gravity(cp, system->sunBody, system->sunModel);
                for (int p = 0; p < system->planetCount; p++) {
                    body.pos.x = player->body.pos.x - (system->posOnMap.x * TEX_SIZE);
                    body.pos.y = player->body.pos.y - (system->posOnMap.y * TEX_SIZE);
                    body.acc.x = body.acc.y = body.vel.x = body.vel.y = 0;
                    body.mass = PLAYER_MASS;
                    cp = &body;
                    gravity(cp, system->planets[p]->body, system->sunModel);
                }
            }
        }
    }
}
#endif

void update(
    double delta,
    StarSystem **systems,
    Ship *player,
    Input *input,
    int tileSize) {
    applyThrust(&player->body, input);

    applyDragForce(&player->body);

    updateSystemsGravity(systems);

    // updatePlayerGrav(player, systems, delta);

    integrateForce(&player->body, delta);
    integrateSystemsForces(systems, delta);

    applySectorMovement(player, tileSize);
}
