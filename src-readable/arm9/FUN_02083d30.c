// FUN_02083d30 - readable. matched: src/arm9/FUN_02083d30.c
/* Scale a 3D fixed-point vector by a pointed fx32 factor with round-to-nearest shift. */
#include <psz_gameplay_v4.h>

VecFx32 *AreaCam_ScaleVecFx32(VecFx32 *out_vec, const fx32 *scale_ptr, const VecFx32 *in_vec)
{
    fx32 mul = *scale_ptr;
    s64 scaled_x = GP4_FX32_MUL64(in_vec->x, mul);
    s64 scaled_y = GP4_FX32_MUL64(in_vec->y, mul);
    s64 scaled_z = GP4_FX32_MUL64(in_vec->z, mul);

    return vec3_set(out_vec, GP4_AS_S32((scaled_x + 2048) >> 12),
                    GP4_AS_S32((scaled_y + 2048) >> 12), GP4_AS_S32((scaled_z + 2048) >> 12));
}
