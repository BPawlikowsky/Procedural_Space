#include "include/test_update.h"
#include "include/expect.h"
#include <stdio.h>

static const double fixedStepSize = (1.0 / 60.0);

void test_update_player_controls(void) {
    // TEST 1 pos.x cross boundry
    // given
    StarSystem system = {0};
    Planet *planet = {0};
    Planet **planets = malloc(sizeof(Planet *));
    planets[0] = planet;
    system.planets = planets;
    system.starSize = 0;
    StarSystem **systems = malloc(sizeof(StarSystem *) * STAR_MAP_SIZE);
    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        systems[x] = malloc(sizeof(StarSystem) * STAR_MAP_SIZE);
        for (int y = 0; y < STAR_MAP_SIZE; y++) {
            systems[x][y] = system;
        }
    }
    Ship testShip = {0};
    testShip.body.pos.x = 1023.99;
    testShip.body.pos.y = 0.0;
    testShip.sector.x = 1;
    testShip.sector.y = 1;
    testShip.body.acc.x = 0;
    testShip.body.acc.y = 0;
    testShip.body.vel.x = 0;
    testShip.body.vel.y = 0;

    Input testInput = {0};
    testInput.right = true;

    // when
    update(fixedStepSize, systems, &testShip, &testInput, TEX_SIZE);

    // then
    double expected =
        1023.99 + (120.0 * fixedStepSize * fixedStepSize) - 1024.0;
    expect(testShip.body.pos.x, expected);
    testInput.right = false;

    // TEST 2 pos.y cross boundry
    // given
    testShip.body.pos.x = 0.0;
    testShip.body.pos.y = 1023.99;
    testShip.sector.x = 1;
    testShip.sector.y = 1;
    testShip.body.acc.x = 0;
    testShip.body.acc.y = 0;
    testShip.body.vel.x = 0;
    testShip.body.vel.y = 0;

    testInput.down = true;

    // when
    update(fixedStepSize, systems, &testShip, &testInput, TEX_SIZE);

    // then
    expect(testShip.body.pos.y, expected);
    testInput.down = false;

    // TEST 3 sector upper boundry X
    // given
    testShip.body.pos.x = 1023.99;
    testShip.body.pos.y = 0.0;
    testShip.sector.x = WORLD_W - 1;
    testShip.sector.y = 1;
    testShip.body.acc.x = 0;
    testShip.body.acc.y = 0;
    testShip.body.vel.x = 0;
    testShip.body.vel.y = 0;

    testInput.right = true;

    // when
    update(fixedStepSize, systems, &testShip, &testInput, TEX_SIZE);

    // then
    expect(testShip.body.pos.x, 1024.0);
    expect(testShip.body.vel.x, 0.0);
    testInput.right = false;

    // TEST 4 sector upper boundry Y
    // given
    testShip.body.pos.x = 0.0;
    testShip.body.pos.y = 1023.99;
    testShip.sector.x = 1;
    testShip.sector.y = WORLD_H - 1;
    testShip.body.acc.x = 0;
    testShip.body.acc.y = 0;
    testShip.body.vel.x = 0;
    testShip.body.vel.y = 0;

    testInput.down = true;

    // when
    update(fixedStepSize, systems, &testShip, &testInput, TEX_SIZE);

    // then
    expect(testShip.body.pos.y, 1024.0);
    expect(testShip.body.vel.y, 0.0);

    printf("test_update_player_controls: PASSED\n");

    for (int x = 0; x < STAR_MAP_SIZE; x++) {
        free(systems[x]);
    }
    free(systems);
    free(planets);
}
