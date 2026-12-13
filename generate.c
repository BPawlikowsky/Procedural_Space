#include "include/generate.h"
SDL_Rect rect = {.w = TEX_SIZE, .h = TEX_SIZE};

void generateMap(int *map) {
    // Generate map
    for (int x = 0; x < SCREEN_WIDTH / 10; x++) {
        for (int y = 0; y < SCREEN_HEIGHT / 10; y++) {

            SDL_bool bIsStar = SDL_FALSE;

            int nSeed = y << 16 | x;

            uint32_t nState = nSeed;

            bIsStar = Lehmer32(nState) % 256 < 40;

            if (bIsStar) {
                SDL_bool bIsBlueGiant = Lehmer32(nState) % 256 < 1;
                SDL_bool bIsGreenGiant = Lehmer32(nState) % 256 < 2;
                SDL_bool bIsRedGiant = Lehmer32(nState) % 256 < 3;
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

starSystem generateSystem(Allocator *allocator, ivec2d pos, char starType, int starSize,
                          int planetCount, int planetSize) {
    int nSeed = pos.y << 16 | pos.x;

    Uint32 nState = nSeed;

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

    starSystem tileSys;
    tileSys.posOnMap.x = pos.x;
    tileSys.posOnMap.y = pos.y;
    tileSys.starType = starType;
    tileSys.starSize = generateRand(starSize - 3, starSize, nState);

    tileSys.sun.pos.x = (int)(TEX_SIZE / 2.0f);
    tileSys.sun.pos.y = (int)(TEX_SIZE / 2.0f);
    tileSys.sun.r = tileSys.starSize * 10;
    tileSys.sun.mass = 100000 - (10000 * tileSys.starSize);
    tileSys.sun.acc.x = tileSys.sun.acc.y = 0.0f;
    tileSys.sun.vel.x = tileSys.sun.vel.y = 0.0f;
    tileSys.sun.orbit = 0;
    tileSys.sun.color = color;

    tileSys.planetCount = generateRand(1, planetCount, nState);
    AllocatorPtr planets_ptr = allocator_alloc(allocator, sizeof(planet *) * tileSys.planetCount);
    tileSys.planets = planets_ptr.ptr;

    for (int i = 0; i < tileSys.planetCount; i++) {
        AllocatorPtr planet_ptr = allocator_alloc(allocator, sizeof(planet));
        planet *tempPlanet = planet_ptr.ptr;
        tempPlanet->size = generateRand(1, planetSize, nState + i);
        int l = (generateRand(75, (int)(TEX_SIZE / 2) - planetSize * 10, nState + i));
        l += i * 10;
        int x = l * (cos(l)) + TEX_SIZE / 2.0f;
        int y = l * (sin(l)) + (int)(SCREEN_HEIGHT / 2) - (planetSize * 10);
        tempPlanet->pos.x = x;
        tempPlanet->pos.y = y;
        tempPlanet->type = generateRand(1, 3, nState) + 'A';

        initCircle(&tempPlanet->c, tempPlanet->size * 10, l, tileSys.sun);
        tempPlanet->c.mass = tempPlanet->size * 100;
        tempPlanet->c.color.x = generateRand(50, 255, nState + i * 2);
        tempPlanet->c.color.y = generateRand(50, 255, nState + i * 3);
        tempPlanet->c.color.z = generateRand(50, 255, nState + i);

        tileSys.planets[i] = tempPlanet;
    }

    return tileSys;
}

void initCircle(circle *c, float mass, int orbit, circle sun) {
    int nSeed = (int)c->pos.y << 16 | (int)c->pos.x;

    Uint32 nState = nSeed;

    c->mass = mass;
    c->r = c->mass / 2;
    c->orbit = orbit;
    c->pos.x = TEX_SIZE / 2.0f;
    c->pos.y = (TEX_SIZE / 2.0f) - c->orbit;
    ivec3d planetColor = {.x = generateRand(20, 255, nState),
                          .y = generateRand(20, 255, nState),
                          .z = generateRand(20, 255, nState)};
    c->color = planetColor;
    c->vel.x = c->vel.y = c->acc.x = c->acc.y = 0;

    float constval = testOrbit(*c, sun, 0.000528);
    float escVel = c->orbit + (c->orbit * constval);
    fvec2d v = {1, 0};
    v.x = 1;
    v.y = 0;
    v = fvecMagnatudeSet(v, escVel);
    c->vel.x = v.x;
}

float testOrbit(circle c, circle sun, double delta) {
    bool done = false;
    float val = 0.0;
    while (!done) {
        circle test = c;

        if (val > 30.0 * G)
            done = true;

        float escVel = test.orbit + (test.orbit * val);
        fvec2d v = {1, 0};
        v.x = 1;
        v.y = 0;
        v = fvecMagnatudeSet(v, escVel);
        test.vel.x = v.x;

        long int time = 1000 * test.orbit;
        for (long int t = 0; t < time; t++) {
            updateCircle(&test, delta, sun);

            float dist = (fvecMagnatudeGet(fvecSubstract(sun.pos, test.pos)));
            float th = 10;
            if (dist > (TEX_SIZE / 2.0f) || dist > (test.orbit + th) || dist < (test.orbit - th)) {
                val += 0.01;
                break;
            } else if (t > (time - 10)) {
                return val;
            }
        }
    }
    return -1;
}

starSystem generateSystemTile(Allocator *allocator, ivec2d tilePos, int *map) {
    switch (map[tilePos.x + (SCREEN_HEIGHT * tilePos.y)]) {
    case 'S': {
    } break;
    case 'R': {
        return generateSystem(allocator, tilePos, 'R', 10, 3, 3);
    } break;
    case 'G': {
        return generateSystem(allocator, tilePos, 'G', 7, 5, 4);
    } break;
    case 'B': {
        return generateSystem(allocator, tilePos, 'B', 5, 7, 5);
    } break;
    case 'W': {
        return generateSystem(allocator, tilePos, 'W', 4, 10, 6);
    } break;
    }
    starSystem s;

    s.starSize = 0;
    s.starType = 'S';
    s.posOnMap = tilePos;

    return s;
}

void generateSystems(Allocator *allocator, starSystem **system, int *map) {
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            ivec2d pos = {.x = x, .y = y};
            system[x][y] = generateSystemTile(allocator, pos, map);
        }
    }
}
