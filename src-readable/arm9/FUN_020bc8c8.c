// FUN_020bc8c8 - readable. matched: src/arm9/FUN_020bc8c8.c
/* Copy a 2D fixed-point vector from src to dst. */
#include <psz_engine_ext.h>

void Vec2Fx32_Copy(Vec2Ext *dst, const Vec2Ext *src)
{
    dst->x = src->x;
    dst->y = src->y;
}
