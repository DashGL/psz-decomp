// FUN_020bf694 - readable. matched: src/arm9/FUN_020bf694.c
/* Initialize a 2D collision shape as a line segment from start_pt to end_pt. */
#include <psz_engine_v4.h>

void Col2DSegment_Init(Col2DShape *shape, const Col2DVec2 *start_pt, const Col2DVec2 *end_pt)
{
    shape->type = COL2D_SHAPE_SEGMENT;
    Vec2Fx32_Copy2D(&shape->origin, start_pt);
    Vec2Fx32_Copy2D(&shape->end_or_axis_x, end_pt);
}
