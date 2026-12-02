// FUN_020bfdc8 - readable. matched: src/arm9/FUN_020bfdc8.c
/* Test a 2D shape against a circle and invert the resulting separation vector. */
#include <psz_engine_v4.h>

s32 Col2D_TestShapeVsCircle(const void *shape, const void *circle, Col2DVec2 *out_mtv)
{
    s32 collided = Col2D_TestCircleVsShape(circle, shape, out_mtv);

    if (collided && out_mtv) {
        out_mtv->x = ENG4_NEGATE_U32(out_mtv->x);
        out_mtv->y = ENG4_NEGATE_U32(out_mtv->y);
    }
    return collided;
}
