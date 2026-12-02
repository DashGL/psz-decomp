// FUN_020c03d0 - readable. matched: src/arm9/FUN_020c03d0.c
/* Clamp a 2D fixed-point position to the inclusive min/max bounds of a rectangle. */
#include <psz_engine_v3.h>

void Vec2Fx32_ClampToRect(const Vec2Fx32 *point, Rect2Fx32 bounds, Vec2Fx32 *out_point)
{
    out_point->x = point->x;
    if (out_point->x < bounds.min.x)
        out_point->x = bounds.min.x;
    if (out_point->x > bounds.max.x)
        out_point->x = bounds.max.x;
    out_point->y = point->y;
    if (out_point->y < bounds.min.y)
        out_point->y = bounds.min.y;
    if (out_point->y > bounds.max.y)
        out_point->y = bounds.max.y;
}
