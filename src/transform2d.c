#include "include/vector.h"
#include <stddef.h>

vec2d rotatePoint(vec2d p, double angle) {
    /*
    | cos@ -sin@ |   | x |   | cos@ * x + (-sin@ * y) |
    | sin@  cos@ | X | y | = | sin@ * x +   cos@ * y  |
    */
    double c = cos(angle);
    double s = sin(angle);
    double x = c * p.x - s * p.y;
    double y = s * p.x + c * p.y;
    return (vec2d){x, y};
}

void rotatePoints(vec2d *(points[]), size_t pointCount, double angle) {
    for (size_t i = 0; i < pointCount; i++)
        *points[i] = rotatePoint(*points[i], angle);
}

vec2d scalePoint(vec2d p, double factor) { return vecMagnatudeSet(p, factor); }
void scalePoints(vec2d *(points[]), size_t pointCount, double factor) {
    for (size_t i = 0; i < pointCount; i++)
        *points[i] = vecMagnatudeSet(*points[i], factor);
}
