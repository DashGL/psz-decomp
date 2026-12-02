// FUN_020bbfbc - readable. matched: src/arm9/FUN_020bbfbc.c
/* Rotate a 3D fixed-point vector in-place around the Y axis using the sin/cos lookup table. */
#include <psz_engine.h>

void Math_RotateVecY(VecFx32 *vec, s32 angle)
{
    s32 sin_val = g_TrigSinCosLut[(angle >> TRIG_ANGLE_SHIFT) * TRIG_PAIR_STRIDE];
    s32 cos_val = g_TrigSinCosLut[(angle >> TRIG_ANGLE_SHIFT) * TRIG_PAIR_STRIDE + 1];
    fx32 orig_x = vec->x;
    fx32 orig_z = vec->z;

    vec->x = ENGINE_FX_MUL_ROUND(orig_x, cos_val) + ENGINE_FX_MUL_ROUND(orig_z, sin_val);
    vec->z = ENGINE_FX_MUL_ROUND(orig_z, cos_val) - ENGINE_FX_MUL_ROUND(orig_x, sin_val);
}
