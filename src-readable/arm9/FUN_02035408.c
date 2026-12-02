// FUN_02035408 - readable. matched: src/arm9/FUN_02035408.c
// Assign all three fixed-point components of a 3D vector.
#include <psz_core.h>

void vec3_set(VecFx32 *dst, fx32 x, fx32 y, fx32 z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}
