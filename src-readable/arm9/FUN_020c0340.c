// FUN_020c0340 - readable. matched: src/arm9/FUN_020c0340.c
/* Build an axis-aligned 2D OBB frame from bounds and test it against another shape. */
#include <psz_engine_v3.h>

s32 Col2D_TestRectVsShape(const Rect2Fx32 *bounds, void *other, Vec2Fx32 *out_mtv)
{
    Obb2DFrame obb;

    Vec2Fx32_Add(&obb.center, &bounds->max, &bounds->min);
    Vec2Fx32_Scale(&obb.center, COL2D_HALF_SCALE);
    Vec2Fx32_Copy(&obb.axis_x, g_UnitAxisX2D);
    Vec2Fx32_Copy(&obb.axis_y, g_UnitAxisY2D);
    obb.half_extents.x = ENG3_HALF_DIFF(bounds->max.x, bounds->min.x);
    obb.half_extents.y = ENG3_HALF_DIFF(bounds->max.y, bounds->min.y);
    return Col2D_TestObbVsShape(&obb, other, out_mtv);
}
