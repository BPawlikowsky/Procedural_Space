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

void gravity(Body *body, Body attractor, StelarObjectModel attractorModel) {
    vec2d diff = vecSubstract(attractor.pos, body->pos);
    double dist = vecMagnatudeGet(diff);

    if (dist <= attractorModel.r)
        dist = attractorModel.r;

    double r = toAU(dist);

    double distSq = (r * r);
    double strength = (GRAVITATIONAL_CONSTANT * attractor.mass) / distSq;
    vec2d unitDir = vecNormalize(diff);
    vec2d vel = vecMagnatudeSet(unitDir, fromAU(strength));
    body->acc.x += vel.x;
    body->acc.y += vel.y;
}

float zoomCalc(Ship *player) {
    return floatRange(0, 100, nMaxZoom, nMinZoom,
                      (player->body.vel.x > player->body.vel.y) ? player->body.vel.x
                                                                : player->body.vel.y);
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

double fromAU(double val) { return doubleRange(0, MAX_AU, 0, TEX_SIZE / 2.0, val); }

double toAU(double val) { return doubleRange(0, TEX_SIZE / 2.0, 0, MAX_AU, val); }
