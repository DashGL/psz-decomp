// FUN_02036848 - readable. matched: src/arm9/FUN_02036848.c
/* Add a 3D fixed-point vector into an accumulator vector in place. */
#include <psz_stage_v2.h>

VecFx32 *Vec3Fx32_AddAssign(VecFx32 *accum, const VecFx32 *delta)
{
    accum->x += delta->x;
    accum->y += delta->y;
    accum->z += delta->z;
    return accum;
}
