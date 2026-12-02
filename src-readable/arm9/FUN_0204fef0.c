// FUN_0204fef0 - readable. matched: src/arm9/FUN_0204fef0.c
/* Copy a 3-component fixed-point vector word-by-word for stage geometry. */
#include <psz_stage_ext.h>

void StageVec3_CopyWords(VecFx32 *dst_vec, const VecFx32 *src_vec)
{
    dst_vec->x = src_vec->x;
    dst_vec->y = src_vec->y;
    dst_vec->z = src_vec->z;
}
