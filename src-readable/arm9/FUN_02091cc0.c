// FUN_02091cc0 - readable. matched: src/arm9/FUN_02091cc0.c
/* Scale a 3D fixed-point vector by an fx32 factor with rounding and store it into the output vector. */
#include <psz_ui_v4.h>

void CurveSpline_ScaleVec3(VecFx32 *dst_vec, const VecFx32 *src_vec, const fx32 *scale_ptr)
{
    fx32 mult = *scale_ptr;
    fx32 scaled_x = Ui_Fx32Mul(src_vec->x, mult);
    fx32 scaled_y = Ui_Fx32Mul(src_vec->y, mult);
    fx32 scaled_z = Ui_Fx32Mul(src_vec->z, mult);

    vec3_set(dst_vec, scaled_x, scaled_y, scaled_z);
}
