// FUN_020c0220 - readable. matched: src/arm9/FUN_020c0220.c
/* Test shape_a against segment shape_b and invert the output separation vector. */
#include <psz_engine_v3.h>

s32 Col2D_TestShapeVsSegment(void *shape_a, void *shape_b, Vec2Fx32 *out_mtv)
{
    s32 collided = Col2D_TestSegmentVsShape(shape_b, shape_a, out_mtv);
    if (collided && out_mtv) {
        out_mtv->x = ENG3_NEGATE_U32(out_mtv->x);
        out_mtv->y = ENG3_NEGATE_U32(out_mtv->y);
    }
    return collided;
}
