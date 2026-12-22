#pragma once
#include <math.h>

typedef struct {
    int x;
    int y;
} ivec2d;
typedef struct {
    float x;
    float y;
} fvec2d;
typedef struct {
    double x;
    double y;
} vec2d;
typedef struct {
    int x;
    int y;
    int z;
} ivec3d;

int ivecDistance(ivec2d vec1, ivec2d vec2);
float fvecDistance(fvec2d vec1, fvec2d vec2);
ivec2d ivecAdd(ivec2d vec1, ivec2d vec2);
fvec2d fvecAdd(fvec2d vec1, fvec2d vec2);
vec2d vecAdd(vec2d vec1, vec2d vec2);
ivec2d ivecSubstract(ivec2d vec1, ivec2d vec2);
fvec2d fvecSubstract(fvec2d vec1, fvec2d vec2);
vec2d vecSubstract(vec2d vec1, vec2d vec2);
int ivecMagnatudeGet(ivec2d vec);
double fvecMagnatudeGet(fvec2d vec);
double vecMagnatudeGet(vec2d vec);
ivec2d ivecMagnatudeSet(ivec2d vec, int mag);
fvec2d fvecMagnatudeSet(fvec2d vec, float mag);
vec2d vecMagnatudeSet(vec2d vec, double mag);
fvec2d fvecNormalize(fvec2d vec);
vec2d vecNormalize(vec2d vec);
float constrainf(float x, float min, float max);
double fDotProduct(fvec2d vec1, fvec2d vec2);
