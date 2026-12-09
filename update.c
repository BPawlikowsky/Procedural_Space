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

void updateArrDims(float zoom, int *arrDim) {
  if (zoom < 0.9f) {
    switch ((int)((1.0f - zoom) * 10.0f)) {
    case 1:
      *arrDim = 2;
      break;
    case 2:
    case 3:
      *arrDim = 2;
      break;
    case 4:
    case 5:
      *arrDim = 2;
      break;
    case 6:
    case 7:
      *arrDim = 2;
      break;
    case 8:
    case 9:
      *arrDim = 3;
      break;
    }
  } else {
    *arrDim = 2;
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
  c->acc.x = 0;
  c->acc.y = 0;
}

int updateTPos(ship *player, ivec2d *tPos, starSystem **systems, int arrMax) {
  int pX = (int)(player->pos.x / TEX_SIZE);
  int pY = (int)(player->pos.y / TEX_SIZE);
  if (tPos->x != pX || tPos->y != pY) {

    if (tPos->x < pX)
      shiftTilesLeft(*tPos, systems, arrMax);
    if (tPos->x > pX)
      shiftTilesRight(*tPos, systems, arrMax);
    if (tPos->y < pY)
      shiftTilesUp(*tPos, systems, arrMax);
    if (tPos->y > pY)
      shiftTilesDown(*tPos, systems, arrMax);

    tPos->x = (int)(player->pos.x / TEX_SIZE);
    tPos->y = (int)(player->pos.y / TEX_SIZE);
    return 1;
  }
  return 0;
}

void updateControls(ship *player, float delta, int tileSize) {
  int accel = 200;
  const Uint8 *state = SDL_GetKeyboardState(NULL);
  float velMag = fvecMagnatudeGet(player->vel);

  if (state[SDL_SCANCODE_UP] && velMag < nTopSpeed) {
    player->acc.y -= accel;
  } else if (state[SDL_SCANCODE_DOWN] && velMag < nTopSpeed) {
    player->acc.y += accel;
  } else if (state[SDL_SCANCODE_LEFT] && velMag < nTopSpeed) {
    player->acc.x -= accel;
  } else if (state[SDL_SCANCODE_RIGHT] && velMag < nTopSpeed) {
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
  if (player->pos.x < 0) {
    SDL_bool isSectorXZero = player->sector.x == 0;
    player->sector.x = isSectorXZero ? 0 : player->sector.x--;
    player->pos.x = isSectorXZero ? 0 : tileSize;
  }
  if (player->pos.y < 0) {
    SDL_bool isSectorYZero = player->sector.y == 0;
    player->sector.y = isSectorYZero ? 0 : player->sector.y--;
    player->pos.y = isSectorYZero ? 0 : tileSize;
  }
  if (player->pos.x > TEX_SIZE) {
    SDL_bool isSectorOutOfBounds = player->sector.x == STAR_MAP_SIZE;
    player->sector.x = isSectorOutOfBounds ? STAR_MAP_SIZE : player->sector.x++;
    player->pos.x = isSectorOutOfBounds ? STAR_MAP_SIZE : 0;
  }
  if (player->pos.y > TEX_SIZE) {
    SDL_bool isSectorOutOfBounds = player->sector.y == STAR_MAP_SIZE;
    player->sector.y = isSectorOutOfBounds ? STAR_MAP_SIZE : player->sector.y++;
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

void updateShipAngle(ship *p, ShipModel *m) {
  fvec2d p1 = {m->points[0]->x, m->points[0]->y};
  fvec2d p2 = {m->points[0]->x + p->vel.x, m->points[0]->y + p->vel.y};
  static double lastang;

  double angle = atan2(p2.x - p1.x, p1.y - p2.y);
  SDL_bool cw = SDL_TRUE;
  if (angle < lastang) {
    cw = SDL_FALSE;
  }
  lastang = angle;

  p1 = fvecNormalize(p1);
  p2 = fvecNormalize(p2);
  double dp = fDotProduct(p1, p2);
  angle = acos(dp);

  for (int i = 0; i < 6; i++) {
    float x = m->points[i]->x;
    float y = m->points[i]->y;
    float px = 0;
    float py = 0;
    if (cw) {
      px = (x * cos(angle)) - (y * sin(angle));
      py = (x * sin(angle)) + (y * cos(angle));
    } else {
      px = (x * cos(angle)) + (y * sin(angle));
      py = (x * -sin(angle)) + (y * cos(angle));
    }

    int danger = 100;
    if (px < danger && py < danger && px > -danger && py > -danger) {
      m->points[i]->x = px;
      m->pointsd[i]->x = px + (int)(SCREEN_WIDTH / 2);
      m->points[i]->y = py;
      m->pointsd[i]->y = py + (int)(SCREEN_HEIGHT / 2);
    } else {
      px = m->points[i]->x;
      m->pointsd[i]->x = px + (int)(SCREEN_WIDTH / 2);
      py = m->points[i]->y;
      m->pointsd[i]->y = py + (int)(SCREEN_HEIGHT / 2);
    }
  }
}

void updatePlayerGrav(ship *player, starSystem **systems, int arrMax,
                      double delta) {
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

void update(double delta, starSystem **systems, ship *player, ivec2d tPos,
            Camera *cam, ShipModel *shipModel) {
  updatePlayerGrav(player, systems, cam->arrMax, delta);
  updateShipAngle(player, shipModel);

  updateArrDims(cam->zoom, &cam->arrDim);
  cam->arrMax = (2 * cam->arrDim) - 1;
  cam->zoom = zoomCalc(player);
  updateTPos(player, &tPos, systems, cam->arrMax);

  updateSystems(tPos, systems, cam->arrMax);
  updateTileCirclesPos(systems, delta, cam->arrMax);
}