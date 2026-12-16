#include "include/test_update.h"
#include <assert.h>
#include <stdio.h>

void test_update_controls(void) {
    // TEST 1 pos.x cross boundry
    // given
    ship testShip = {0};
    testShip.pos.x = 1023.90f;
    testShip.pos.y = 0.0f;
    testShip.sector.x = 1;
    testShip.sector.y = 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    Input testInput = {0};
    testInput.right = true;

    // when
    updateControls(&testShip, &testInput, 1.0 / 60.0, 1024);

    // then
    assert(testShip.pos.x == (1023.9f + (200.0f / 60.0f) - 1024.0f));
    testInput.right = false;

    // TEST 2 pos.y cross boundry
    // given
    testShip.pos.x = 0.0f;
    testShip.pos.y = 1023.90f;
    testShip.sector.x = 1;
    testShip.sector.y = 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.down = true;

    // when
    updateControls(&testShip, &testInput, 1.0 / 60.0, 1024);

    // then
    assert(testShip.pos.y == (1023.9f + (200.0f / 60.0f) - 1024.0f));
    testInput.down = false;

    // TEST 3 sector upper boundry X
    // given
    testShip.pos.x = 1023.90f;
    testShip.pos.y = 0.0f;
    testShip.sector.x = WORLD_W - 1;
    testShip.sector.y = 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.right = true;

    // when
    updateControls(&testShip, &testInput, 1.0 / 60.0, 1024);

    // then
    assert(testShip.pos.x == 1024.0f);
    assert(testShip.vel.x == 0.0f);
    testInput.right = false;

    // TEST 4 sector upper boundry Y
    // given
    testShip.pos.x = 0.0f;
    testShip.pos.y = 1023.90f;
    testShip.sector.x = 1;
    testShip.sector.y = WORLD_H - 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.down = true;

    // when
    updateControls(&testShip, &testInput, 1.0 / 60.0, 1024);

    // then
    assert(testShip.pos.y == 1024.0f);
    assert(testShip.vel.y == 0.0f);

    printf("test_update_controls: PASSED\n");
}
