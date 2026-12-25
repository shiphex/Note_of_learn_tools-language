#ifndef __VEC_H
#define __VEC_H

typedef struct 
{
    float x, y;
} Vec;

float vec_dot(Vec a, Vec b);

#endif