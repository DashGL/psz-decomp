// FUN_020bf73c - readable. matched: src/arm9/FUN_020bf73c.c
/* Compute the 2D bounding circle (center + radius) for a circle, AABB, or OBB collision shape. */
#include "psz_upper_v7.h"

void ColShape_ComputeBoundCircle(UpperColShape *shape, UpperColBoundCircle *out_circle)
{
    UpperVec2 half_ext, axis_u;
    UpperVec2 axis_v, diag_vec;
    switch (shape->shape_type) {
    case 0:
        UPPER7_COPY_VEC2(&out_circle->center, &shape->params[0]);
        out_circle->radius = shape->params[2];
        break;
    case 1: {
        s32 mid_x = (shape->params[0] + shape->params[2]) / 2;
        s32 mid_y = (shape->params[1] + shape->params[3]) / 2;
        half_ext.x = shape->params[2] - mid_x;
        half_ext.y = shape->params[3] - mid_y;
        out_circle->center.x = mid_x;
        out_circle->center.y = mid_y;
        out_circle->radius = FX_Sqrt(Vec2_LengthSqFx(&half_ext));
        break;
    }
    case 2:
        UPPER7_COPY_VEC2(&axis_u, &shape->params[2]);
        Vec2_ScaleFx(&axis_u, shape->params[6]);
        UPPER7_COPY_VEC2(&axis_v, &shape->params[4]);
        Vec2_ScaleFx(&axis_v, shape->params[7]);
        Vec2_Add(&diag_vec, &axis_u, &axis_v);
        Vec2_Copy(&out_circle->center, &shape->params[0]);
        out_circle->radius = FX_Sqrt(Vec2_LengthSqFx(&diag_vec));
        break;
    }
}
