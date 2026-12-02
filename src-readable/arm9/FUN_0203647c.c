// FUN_0203647c - readable. matched: src/arm9/FUN_0203647c.c
/* Compute the component-wise sum of two 3D fixed-point vectors and store via vec3_set. */
#include <psz_stage_col.h>

void StageVec3_Add(VecFx32 *dst_vec, const VecFx32 *lhs_vec, const VecFx32 *rhs_vec)
{
    fx32 sum_x = lhs_vec->x + rhs_vec->x;
    fx32 sum_y = lhs_vec->y + rhs_vec->y;
    fx32 sum_z = lhs_vec->z + rhs_vec->z;
    vec3_set(dst_vec, sum_x, sum_y, sum_z);
}
