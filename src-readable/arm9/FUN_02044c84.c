// FUN_02044c84 - readable. matched: src/arm9/FUN_02044c84.c
/* Build a 2D circle, axis-aligned box, or oriented box collision primitive from shape parameters. */
#include <psz_stage_v5.h>

s32 ColliderShape_Build2DGeomV5(void *out_geom, ColShapeGeomV5 *shape, VecFx32 *world_pos, s32 yaw_angle)
{
    ColVec2V5 center;

    center.x = world_pos->x;
    center.y = world_pos->z;
    if (STAGE_V5_IS_EQ_BOOL(shape->shape_kind, COL_SHAPE_CIRCLE)) {
        if (shape->dim_a >= 0) {
            ColGeom_MakeCircleV5(out_geom, &center, shape->dim_a);
            return 1;
        }
        return 0;
    }
    if (STAGE_V5_IS_EQ_BOOL(shape->shape_kind, COL_SHAPE_RECT)) {
        s32 width = shape->dim_a;
        s32 depth = shape->dim_b;
        if (width > 0 && depth > 0) {
            if (yaw_angle == COL_ANGLE_Q1_M1)
                yaw_angle = COL_ANGLE_Q1;
            else if (yaw_angle == COL_ANGLE_Q2_M1)
                yaw_angle = COL_ANGLE_Q2;
            else if (yaw_angle == COL_ANGLE_Q3_M1)
                yaw_angle = COL_ANGLE_Q3;
            else if (yaw_angle == COL_ANGLE_FULL_M1)
                yaw_angle = 0;

            if (yaw_angle % COL_ANGLE_Q1 == 0) {
                if (yaw_angle == 0 || yaw_angle == COL_ANGLE_Q2) {
                    center.x -= STAGE_V5_U32(width >> 1);
                    center.y -= STAGE_V5_U32(depth >> 1);
                    ColGeom_MakeAABB2DV5(out_geom, &center, width, depth);
                } else {
                    center.x -= STAGE_V5_U32(depth >> 1);
                    center.y -= STAGE_V5_U32(width >> 1);
                    ColGeom_MakeAABB2DV5(out_geom, &center, depth, width);
                }
            } else
                ColGeom_MakeOBB2DV5(out_geom, &center, width, depth, yaw_angle);
            return 1;
        }
        return 0;
    }
    return 0;
}
