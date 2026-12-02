// FUN_020c020c - readable. matched: src/arm9/FUN_020c020c.c
/* Copy a 2D fixed-point vector into dst and scale it in place. */
#include <psz_engine_v3.h>

void Vec2Fx32_CopyScaled(Vec2Fx32 *dst, const Vec2Fx32 *src, fx32 scale)
{
    dst->x = src->x;
    dst->y = src->y;
    Vec2Fx32_Scale(dst, scale);
}
