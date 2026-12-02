// FUN_02036348 - readable. matched: src/arm9/FUN_02036348.c
/* Compute the component-wise difference of two 3D fixed-point vectors. */
#include <psz_stage_v2.h>

void Vec3Fx32_Sub(VecFx32 *out_vec, const VecFx32 *lhs, const VecFx32 *rhs)
{
    vec3_set(out_vec, lhs->x - rhs->x, lhs->y - rhs->y, lhs->z - rhs->z);
}
