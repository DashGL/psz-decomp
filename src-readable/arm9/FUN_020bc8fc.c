// FUN_020bc8fc - readable. matched: src/arm9/FUN_020bc8fc.c
/* Subtract two 2D fixed-point vectors component-wise (out_diff = lhs - rhs). */
#include <psz_engine_v2.h>

void Vec2Fx_Sub(Vec2Fx32 *out_diff, const Vec2Fx32 *lhs, const Vec2Fx32 *rhs)
{
    fx32 diff_y = lhs->y - rhs->y;
    fx32 diff_x = lhs->x - rhs->x;

    out_diff->x = diff_x;
    out_diff->y = diff_y;
}
