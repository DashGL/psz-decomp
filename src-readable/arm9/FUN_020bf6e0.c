// FUN_020bf6e0 - readable. matched: src/arm9/FUN_020bf6e0.c
/* Initialize a 2D OBB shape from center, width, height, and 16-bit rotation angle. */
#include <psz_engine_v4.h>

void Col2DObb_InitFromAngle(
    Col2DShape *shape, const Col2DVec2 *center, fx32 width, fx32 height, u16 angle)
{
    s32 lut_idx;

    shape->type = COL2D_SHAPE_OBB;
    Vec2Fx32_Copy2D(&shape->origin, center);
    shape->half_extents.x = ENG4_HALF_S32(width);
    shape->half_extents.y = ENG4_HALF_S32(height);
    lut_idx = ENG4_ANGLE_TO_LUT(angle);
    shape->axis_y.x = g_FxSinCosTable[2 * lut_idx];
    shape->axis_y.y = g_FxSinCosTable[2 * lut_idx + 1];
    angle = ENG4_ANGLE_PLUS_90(angle);
    lut_idx = ENG4_ANGLE_TO_LUT(angle);
    shape->end_or_axis_x.x = g_FxSinCosTable[2 * lut_idx];
    shape->end_or_axis_x.y = g_FxSinCosTable[2 * lut_idx + 1];
}
