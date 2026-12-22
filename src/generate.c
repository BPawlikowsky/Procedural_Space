#include "include/generate.h"
#include "include/logger.h"
#include "include/utils.h"
#include "include/vector.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

void generateMap(int *map) {
    // Generate map
    for (int x = 0; x < SCREEN_WIDTH / 10; x++) {
        for (int y = 0; y < SCREEN_HEIGHT / 10; y++) {

            bool bIsStar = false;

            int nSeed = y << 16 | x;

            uint32_t nState = nSeed;

            bIsStar = Lehmer32(nState) % 256 < 40;

            if (bIsStar) {
                bool bIsBlueGiant = Lehmer32(nState) % 256 < 1;
                bool bIsGreenGiant = Lehmer32(nState) % 256 < 2;
                bool bIsRedGiant = Lehmer32(nState) % 256 < 3;
                if (bIsRedGiant) {
                    map[x + (y * SCREEN_HEIGHT)] = 'R';
                    if (bIsGreenGiant) {
                        map[x + (y * SCREEN_HEIGHT)] = 'G';
                        if (bIsBlueGiant) {
                            map[x + (y * SCREEN_HEIGHT)] = 'B';
                        }
                    }
                } else
                    map[x + (y * SCREEN_HEIGHT)] = 'W';
            } else
                map[x + (y * SCREEN_HEIGHT)] = 'S';
        }
    }
}

StarSystem generateSystem(
    Allocator *allocator,
    ivec2d pos,
    char starType,
    int starSize,
    int planetCount,
    int planetSize) {
    int nSeed = pos.y << 16 | pos.x;

    uint32_t nState = nSeed;

    ivec3d color;
    switch (starType) {
    case 'R':
        color.x = 255;
        color.y = 0;
        color.z = 0;
        break;
    case 'G':
        color.x = 0;
        color.y = 255;
        color.z = 0;
        break;
    case 'B':
        color.x = 0;
        color.y = 0;
        color.z = 255;
        break;
    default:
        color.x = 255;
        color.y = 255;
        color.z = 255;
        break;
    }

    StarSystem tileSys;
    tileSys.posOnMap.x = pos.x;
    tileSys.posOnMap.y = pos.y;
    tileSys.starType = starType;
    tileSys.starSize = generateRand(starSize - 3, starSize, nState);

    tileSys.sunBody.pos.x = (int)(TEX_SIZE / 2.0f);
    tileSys.sunBody.pos.y = (int)(TEX_SIZE / 2.0f);
    tileSys.sunModel.r = tileSys.starSize * 10;
    tileSys.sunBody.mass = (double)tileSys.starSize;
    tileSys.sunBody.acc.x = tileSys.sunBody.acc.y = 0.0f;
    tileSys.sunBody.vel.x = tileSys.sunBody.vel.y = 0.0f;
    tileSys.sunModel.color = color;

    tileSys.planetCount = generateRand(1, planetCount, nState);
    AllocatorPtr planets_ptr =
        allocator_alloc(allocator, sizeof(Planet *) * tileSys.planetCount);
    tileSys.planets = planets_ptr.ptr;

    for (int i = 0; i < tileSys.planetCount; i++) {
        AllocatorPtr planet_ptr = allocator_alloc(allocator, sizeof(Planet));
        Planet *tempPlanet = planet_ptr.ptr;
        tempPlanet->size = generateRand(1, planetSize, nState + i);
        int planetOrbit = (generateRand(
            tileSys.sunModel.r * 1.5, (int)(TEX_SIZE / 2), nState + i));

        initCircle(
            &tempPlanet->body, tempPlanet->size, planetOrbit, tileSys.sunBody,
            &tempPlanet->model);

        tempPlanet->pos.x = tempPlanet->body.pos.x;
        tempPlanet->pos.y = tempPlanet->body.pos.y;

        tempPlanet->type = generateRand(1, 3, nState) + 'A';

        tempPlanet->model.color.x = generateRand(50, 255, nState + i * 2);
        tempPlanet->model.color.y = generateRand(50, 255, nState + i * 3);
        tempPlanet->model.color.z = generateRand(50, 255, nState + i);

        tileSys.planets[i] = tempPlanet;
    }

    return tileSys;
}

void initCircle(
    Body *body, int size, int orbit, Body sun, StelarObjectModel *model) {
    uint32_t nState;

    body->mass = (double)size / SUN_MASS;
    model->r = (int)(body->mass * SUN_MASS * VISUAL_PLANET_SCALING) / 2;

    double x = orbit * (cos(orbit)) + ((double)TEX_SIZE / 2.0);
    double y = orbit * (sin(orbit)) + ((double)TEX_SIZE / 2.0);
    body->pos.x = x;
    body->pos.y = y;

    uint32_t nSeed = (int)y << 16 | (int)x;

    nState = nSeed;

    ivec3d planetColor = {
        .x = generateRand(20, 255, nState),
        .y = generateRand(20, 255, nState),
        .z = generateRand(20, 255, nState)};
    model->color = planetColor;
    body->vel.x = body->vel.y = body->acc.x = body->acc.y = 0;

    vec2d orbitalDir = getOrbitalVelocity(body, &sun);
    body->vel.x = orbitalDir.x;
    body->vel.y = orbitalDir.y;
}

vec2d getOrbitalVelocity(Body *body, Body *attractor) {

    vec2d diff = vecSubstract(body->pos, attractor->pos);
    double dist = vecMagnatudeGet(diff);
    double r = toAU(dist);
    double speed =
        sqrt(GRAVITATIONAL_CONSTANT * (attractor->mass + body->mass) / r);

    assert(speed > 0.0 && isfinite(speed));

    bool clockwise = (bool)generateRand(0, 2, attractor->mass);
    vec2d unitDir = vecNormalize(
        clockwise ? (vec2d){-diff.y, diff.x} : (vec2d){diff.y, -diff.x});
    vec2d orbitalDir = vecMagnatudeSet(unitDir, fromAU(speed));

    logDebug("v.x: %f, v.y: %f\n", unitDir.x, unitDir.y);
    logDebug(
        "sun.mass: %f,body.mass: %f, distance: %f, orbital speed: %f\n",
        attractor->mass, body->mass, dist, speed);

    return orbitalDir;
}

StarSystem generateSystemTile(Allocator *allocator, ivec2d tilePos, int *map) {
    switch (map[tilePos.x + (SCREEN_HEIGHT * tilePos.y)]) {
    case 'S': {
    } break;
    case 'R': {
        return generateSystem(
            allocator,
            tilePos,
            'R',
            10,
            3,
            3);
    } break;
    case 'G': {
        return generateSystem(
            allocator,
            tilePos,
            'G',
            7,
            5,
            4);
    } break;
    case 'B': {
        return generateSystem(
            allocator,
            tilePos,
            'B',
            5,
            7,
            5);
    } break;
    case 'W': {
        return generateSystem(
            allocator,
            tilePos,
            'W',
            4,
            10,
            6);
    } break;
    }
    StarSystem s;

    s.starSize = 0;
    s.starType = 'S';
    s.posOnMap = tilePos;

    return s;
}

void generateSystems(Allocator *allocator, StarSystem **system, int *map) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            ivec2d pos = {.x = x, .y = y};
            system[x][y] = generateSystemTile(allocator, pos, map);
        }
    }
}
