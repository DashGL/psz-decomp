// FUN_020be564 - readable. matched: src/arm9/FUN_020be564.c
/* Copy a 2D collision vector from src to dst. */
#include <psz_engine_ext.h>

void ColVec2_Copy(Vec2Ext *dst, const Vec2Ext *src)
{
    dst->x = src->x;
    dst->y = src->y;
}
