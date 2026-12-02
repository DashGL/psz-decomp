// FUN_020bfa04 - readable. matched: src/arm9/FUN_020bfa04.c
/* Normalize a non-zero 2D fixed-point vector in place using FX_InvSqrt. */
#include <psz_engine_v4.h>

void Vec2Fx32_Normalize(Col2DVec2 *vec)
{
    if (vec->x || vec->y) {
        fx32 inv_len = FX_InvSqrt(Vec2Fx32_MagSq(vec));

        Vec2Fx32_Scale2D(vec, inv_len);
    }
}
