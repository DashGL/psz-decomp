// FUN_020b78d0 - readable. matched: src/arm9/FUN_020b78d0.c
/* Copy a 3D fixed-point vector and normalize it in place if non-zero. */
#include <psz_engine_v2.h>

void Vec3Fx_CopyNormalize(VecFx32 *dst_vec, const VecFx32 *src_vec)
{
    *dst_vec = *src_vec;
    if (dst_vec->x || dst_vec->y || dst_vec->z)
        VEC_Normalize(dst_vec, dst_vec);
}
