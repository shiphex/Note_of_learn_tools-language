#include "vec.h"
#include <stdlib.h>

float vec_dot(Vec a, Vec b){
    return a.x * b.x + a.y + b.y;
}