#include "include/test_update.h"
#include "include/expect.h"
#include <stdio.h>

static const float fixedStepSize = (1.0 / 60.0);

void test_update_controls(void) {
    // TEST 1 pos.x cross boundry
    // given
    ship testShip = {0};
    testShip.pos.x = 1023.99f;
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
    updateControls(&testShip, &testInput, fixedStepSize, 1024);

    // then
    float expected = 1023.99f + (120.0f * fixedStepSize * fixedStepSize) - 1024.0f;
    expectFloat(testShip.pos.x, expected);
    testInput.right = false;

    // TEST 2 pos.y cross boundry
    // given
    testShip.pos.x = 0.0f;
    testShip.pos.y = 1023.99f;
    testShip.sector.x = 1;
    testShip.sector.y = 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.down = true;

    // when
    updateControls(&testShip, &testInput, fixedStepSize, 1024);

    // then
    expectFloat(testShip.pos.y, expected);
    testInput.down = false;

    // TEST 3 sector upper boundry X
    // given
    testShip.pos.x = 1023.99f;
    testShip.pos.y = 0.0f;
    testShip.sector.x = WORLD_W - 1;
    testShip.sector.y = 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.right = true;

    // when
    updateControls(&testShip, &testInput, fixedStepSize, 1024);

    // then
    expectFloat(testShip.pos.x, 1024.0f);
    expectFloat(testShip.vel.x, 0.0f);
    testInput.right = false;

    // TEST 4 sector upper boundry Y
    // given
    testShip.pos.x = 0.0f;
    testShip.pos.y = 1023.99f;
    testShip.sector.x = 1;
    testShip.sector.y = WORLD_H - 1;
    testShip.acc.x = 0;
    testShip.acc.y = 0;
    testShip.vel.x = 0;
    testShip.vel.y = 0;

    testInput.down = true;

    // when
    updateControls(&testShip, &testInput, fixedStepSize, 1024);

    // then
    expectFloat(testShip.pos.y, 1024.0f);
    expectFloat(testShip.vel.y, 0.0f);

    printf("test_update_controls: PASSED\n");
}
