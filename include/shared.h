#ifndef SHARED_H
#define SHARED_H

#include "../include/raylib.h"

typedef unsigned int uint;

typedef enum { FALSE = 0, TRUE = 1 } bool_t;

typedef struct Vec2 {
    uint x;
    uint y;
} Vec2_t;

#endif /* SHARED_H */
