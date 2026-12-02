// FUN_020bcd54 - readable. matched: src/arm9/FUN_020bcd54.c
/* Return 1 if the 2D point lies inclusively within [min_x, max_x] x [min_y, max_y], else 0. */
#include <psz_engine_ext.h>

s32 Bounds2D_ContainsPoint(const s32 *min_x, const s32 *min_y,
                           const s32 *max_x, const s32 *max_y, const Vec2Ext *pt)
{
    s32 miss_min_y = 1;
    s32 miss_max_y = 1;
    s32 miss_x = 1;

    if (pt->x <= *max_x && pt->x >= *min_x)
        miss_x = 0;
    if (!miss_x && pt->y <= *max_y)
        miss_max_y = 0;
    if (!miss_max_y && pt->y >= *min_y)
        miss_min_y = 0;
    if (!miss_min_y)
        return 1;
    return 0;
}
