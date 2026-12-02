// FUN_0205c778 - readable. matched: src/arm9/FUN_0205c778.c
/* NitroSDK VEC_Add: component-wise addition of two 3D fixed-point vectors. */
#include <nitro_sdk.h>

void VEC_Add(const VecFx32 *a, const VecFx32 *b, VecFx32 *ab)
{
    ab->x = a->x + b->x;
    ab->y = a->y + b->y;
    ab->z = a->z + b->z;
}
