// FUN_02034680 - readable. matched: src/arm9/FUN_02034680.c
/* Copy a 3D fixed-point vector from src_vec into dst_vec and return dst_vec. */
#include <psz_stage_col.h>

VecFx32 *StageVec3_Assign(VecFx32 *dst_vec, const VecFx32 *src_vec)
{
    dst_vec->x = src_vec->x;
    dst_vec->y = src_vec->y;
    dst_vec->z = src_vec->z;
    return dst_vec;
}
