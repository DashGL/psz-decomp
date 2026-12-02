// FUN_020c0408 - readable. matched: src/arm9/FUN_020c0408.c
/* Project a 2D point onto an OBB's local axes and clamp to compute the closest point. */
#include <psz_engine_v5.h>

void Col2D_ClosestPointOnObb(const Vec2U32 *point, Col2dObb obb, Vec2U32 *out_closest)
{
    Vec2U32 delta;

    Vec2_Sub(&delta, point, &obb.center);
    out_closest->x = obb.center.x;
    out_closest->y = obb.center.y;
    {
        Vec2U32 *local_axes[2];
        s32 local_extents[2];
        Vec2U32 scaled_axis;
        s32 axis_idx = 0;

        local_axes[0] = &obb.axis[0];
        local_axes[1] = &obb.axis[1];
        local_extents[0] = obb.extent[0];
        local_extents[1] = obb.extent[1];
        for (axis_idx = 0; axis_idx < 2; ++axis_idx) {
            s32 ext_limit;
            s32 proj;
            s32 neg_limit;

            scaled_axis = *local_axes[axis_idx];
            ext_limit = local_extents[axis_idx];
            proj = Vec2_Dot(&delta, &scaled_axis);
            if (proj > ext_limit)
                proj = ext_limit;
            neg_limit = -ext_limit;
            if (proj < neg_limit)
                proj = neg_limit;
            Vec2_ScaleFx(&scaled_axis, proj);
            out_closest->x += scaled_axis.x;
            out_closest->y += scaled_axis.y;
        }
    }
}
