// FUN_020c024c - readable. matched: src/arm9/FUN_020c024c.c
/* Perform a four-axis 2D OBB-OBB separating axis test and optionally output the default normal. */
#include <psz_engine_v5.h>

s32 Col2D_TestObbObb(Col2dObbRaw *obb_a, Col2dObbRaw *obb_b, Vec2U32 *out_normal)
{
    u32 center_delta[2];

    Vec2_Sub(center_delta, obb_a->center, obb_b->center);
    {
        u32 *test_axes[4];
        u32 half_extents[4];
        Col2dObbRaw *other_obbs[4];
        s32 axis_idx = 0;

        test_axes[0] = obb_a->axis0;
        test_axes[1] = obb_a->axis1;
        test_axes[2] = obb_b->axis0;
        test_axes[3] = obb_b->axis1;
        other_obbs[0] = obb_b;
        other_obbs[1] = obb_b;
        other_obbs[2] = obb_a;
        other_obbs[3] = obb_a;
        half_extents[0] = obb_a->extent0;
        half_extents[1] = obb_a->extent1;
        half_extents[2] = obb_b->extent0;
        half_extents[3] = obb_b->extent1;
        for (axis_idx = 0; axis_idx < 4; axis_idx++) {
            u32 *cur_axis = test_axes[axis_idx];
            Col2dObbRaw *other_box = other_obbs[axis_idx];
            s32 proj_dist = Math_AbsS32(Vec2_Dot(center_delta, cur_axis));
            u32 proj_y = ENG5_FX_MUL_U32(other_box->extent1,
                                         Math_AbsS32(Vec2_Dot(cur_axis, other_box->axis1)));

            if (ENG5_S32_ADD_U32(half_extents[axis_idx],
                                 ENG5_FX_MUL_U32(other_box->extent0,
                                                 Math_AbsS32(Vec2_Dot(cur_axis, other_box->axis0))) -
                                 (-proj_y)) < proj_dist)
                return 0;
        }
    }
    if (!out_normal)
        return 1;
    *out_normal = g_Col2dDefaultVecs[3];
    return 1;
}
