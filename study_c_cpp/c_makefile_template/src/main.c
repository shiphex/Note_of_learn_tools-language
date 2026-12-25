#include <stdio.h>
#include "rng/rng.h"
#include "vec/vec.h"

int main(void){
    float dot = vec_dot((Vec){1.2, 2.1}, (Vec){0.5, 0.2});
    
    printf("dot: %f", dot);
    printf("You won %.2f .\n", rng_f());
    return 0;
}
