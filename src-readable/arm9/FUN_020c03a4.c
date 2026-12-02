// FUN_020c03a4 - readable. matched: src/arm9/FUN_020c03a4.c
/* Test shape_a against an axis-aligned 2D rectangle and invert the separation vector. */
#include <psz_engine_v3.h>

s32 Col2D_TestShapeVsRect(void *shape_a, void *rect_b, Vec2Fx32 *out_mtv)
{
    s32 collided = Col2D_TestRectVsShape(rect_b, shape_a, out_mtv);
    if (collided && out_mtv) {
        out_mtv->x = ENG3_NEGATE_U32(out_mtv->x);
        out_mtv->y = ENG3_NEGATE_U32(out_mtv->y);
    }
    return collided;
}
