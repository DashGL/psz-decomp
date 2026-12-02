// FUN_02083a70 - readable. matched: src/arm9/FUN_02083a70.c
/* Scale all three components of a VecFx32 in place by a fixed-point factor with rounding. */
#include <psz_gameplay_v2.h>

void AreaCam_ScaleVecFx32(VecFx32 *vec, fx32 scale_fx)
{
    vec->x = GP2_FX_MUL_ROUND(vec->x, scale_fx);
    vec->y = GP2_FX_MUL_ROUND(vec->y, scale_fx);
    vec->z = GP2_FX_MUL_ROUND(vec->z, scale_fx);
}
