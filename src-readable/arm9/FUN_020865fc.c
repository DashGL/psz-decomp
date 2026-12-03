// FUN_020865fc - readable. matched: src/arm9/FUN_020865fc.c
/* Test whether the target position satisfies optional min/max distance bounds and horizontal cone angle limits. */
#define G8_USE_ARM_ACOS
#include "psz_game_v8.h"

int TargetQuery_TestRangeCone(G8RangeConeQuery *query)
{
    VecFx32 target_pos;
    VecFx32 diff_vec;
    s32 raw_dist;
    if (G8Target_GetPosition(query->target_id, &target_pos)) {
        G8Vec3_Sub(&diff_vec, &target_pos, &query->origin);
        G8Vec3_Length(&raw_dist, &diff_vec);
        {
            s32 dist_val;
            s32 check_flags = query->flags;
            dist_val = G8_BARRIER_LOAD_INT(raw_dist);
            if ((G8_ENUM_BOOL(check_flags & G8_CONE_FLAG_MIN_DIST) && dist_val < query->min_dist) ||
                (G8_ENUM_BOOL(check_flags & G8_CONE_FLAG_MAX_DIST) && dist_val > query->max_dist))
                return 0;
            if (G8_ENUM_BOOL(check_flags & G8_CONE_FLAG_ANGLE_CHECK)) {
                u16 yaw_diff;
                diff_vec.y = 0;
                G8Vec3_NormalizeInPlace(&diff_vec);
                yaw_diff = G8Math_Acos(diff_vec.z);
                if (diff_vec.x < 0)
                    yaw_diff = G8_AS_U16(G8_ANGLE_FULL_TURN - yaw_diff);
                yaw_diff -= query->center_yaw;
                if (yaw_diff >= G8_ANGLE_HALF_TURN)
                    yaw_diff = G8_ANGLE_FULL_TURN - yaw_diff;
                if (yaw_diff > query->half_cone_angle)
                    return 0;
            }
        }
        return 1;
    }
    return 0;
}
