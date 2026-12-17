#include "include/utils.h"
#include "include/vector.h"

int generateRand(int nMin, int nMax, uint32_t nState) {
    return (int)(Lehmer32(nState) % (nMax - nMin)) + nMin;
}

uint32_t Lehmer32(uint32_t state) {
    uint64_t product;
    state += 0xe120fc15;
    product = (uint64_t)state * 0x4a39b70d;

    uint32_t m1 = (product >> 32) ^ product;
    product = (uint64_t)m1 * 0x12fad5c9;
    uint32_t m2 = (product >> 32) ^ product;

    return m2;
}

void gravity(circle *c, circle sun) {
    fvec2d force = fvecSubstract(sun.pos, c->pos);
    double mag = fvecMagnatudeGet(force);
    float distance = constrainf(mag * mag, 25.0, 10000.0);
    double strength = G * (sun.mass * c->mass) / distance;
    force = fvecMagnatudeSet(fvecNormalize(force), strength);

    force.x /= c->mass;
    force.y /= c->mass;
    c->acc.x += force.x;
    c->acc.y += force.y;
}

float zoomCalc(ship *player) {
    return floatRange(0, 100, nMaxZoom, nMinZoom,
                      (player->vel.x > player->vel.y) ? player->vel.x : player->vel.y);
}

int intRange(int oldMin, int oldMax, int newMin, int newMax, int value) {
    int oldRange = oldMax - oldMin;
    int newRange = newMax - newMin;
    return (((value - oldMin) * newRange) / oldRange) + newMin;
}

float floatRange(float oldMin, float oldMax, float newMin, float newMax, float value) {
    float oldRange = oldMax - oldMin;
    float newRange = newMax - newMin;
    return (((value - oldMin) * newRange) / oldRange) + newMin;
}

double doubleRange(double oldMin, double oldMax, double newMin, double newMax, double value) {
    double oldRange = oldMax - oldMin;
    double newRange = newMax - newMin;
    return (((value - oldMin) * newRange) / oldRange) + newMin;
}

double posFromAU(double val) {
    return doubleRange(0, MAX_AU, -TEX_SIZE / 2.0, TEX_SIZE / 2.0, val);
}
double posToAU(double val) { return doubleRange(-TEX_SIZE / 2.0, TEX_SIZE / 2.0, 0, MAX_AU, val); }

void convertPosToAU(vec2d *pos) {
    pos->x = toAU(pos->x);
    pos->y = toAU(pos->y);
}

void convertPosFromAU(vec2d *pos) {
    pos->x = fromAU(pos->x);
    pos->y = fromAU(pos->y);
}

double fromAU(double val) { return doubleRange(0, MAX_AU, 0, TEX_SIZE / 2.0, val); }

double toAU(double val) { return doubleRange(0, TEX_SIZE / 2.0, 0, MAX_AU, val); }
