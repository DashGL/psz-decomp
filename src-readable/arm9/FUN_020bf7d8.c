// FUN_020bf7d8 - readable. matched: src/arm9/FUN_020bf7d8.c
/* Return the sum of individually rounded 12-bit fixed-point squares (x^2 + y^2) of a 2D vector. */
#include <psz_engine_ext.h>

u32 ColVec2_MagSqFx32(const Vec2Ext *vec)
{
    s64 vy = vec->y;
    s64 vx = vec->x;

    return EXT_FX_SQ_ROUND(vx) + EXT_FX_SQ_ROUND(vy);
}
