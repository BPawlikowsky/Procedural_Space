#include "vector.h"
#include <stddef.h>

vec2d rotatePoint(vec2d p, double angle);
void rotatePoints(vec2d *(points[]), size_t pointCount, double angle);
vec2d scalePoint(vec2d p, double factor);
void scalePoints(vec2d *(points[]), size_t pointCount, double factor);
