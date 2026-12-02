// FUN_020991c0 - readable. matched: src/arm9/FUN_020991c0.c
/* Scale all three components of a fixed-point VecFx32 in place using rounded 4.12 fixed-point multiplication. */
#include <psz_ui_v5.h>

VecFx32 *VecFx32_ScaleInPlace(VecFx32 *vec, const s32 *scale_ptr)
{
    s32 scale_fx = *scale_ptr;

    vec->x = UI_FX32_MUL_ROUND(vec->x, scale_fx);
    vec->y = UI_FX32_MUL_ROUND(vec->y, scale_fx);
    vec->z = UI_FX32_MUL_ROUND(vec->z, scale_fx);
    return vec;
}
