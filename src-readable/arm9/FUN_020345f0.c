// FUN_020345f0 - readable. matched: src/arm9/FUN_020345f0.c
// Copy all three fixed-point components from one 3D vector to another.
#include <psz_core.h>

void vec3_copy(VecFx32 *dst, const VecFx32 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
