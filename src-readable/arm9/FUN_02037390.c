// FUN_02037390 - readable. matched: src/arm9/FUN_02037390.c
/* Compute the fx32 squared magnitude of a 3D vector with half-LSB rounding on each component. */
#include <psz_stage_v4.h>

void VecFx32_MagSqrRounded(u32 *out_mag_sqr, const VecFx32 *vec)
{
    s32 cy = vec->y;
    s32 cx = vec->x;
    s32 cz = vec->z;
    *out_mag_sqr = STAGE_V4_FX32_SQR_SUM(cx, cy, cz);
}
