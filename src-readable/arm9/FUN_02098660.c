// FUN_02098660 - readable. matched: src/arm9/FUN_02098660.c
/* Compute a yaw-rotated flank destination around a target, falling back to direct bearing when behind the actor. */
#include <psz_ui_v5.h>

void NpcFollowCtrl_ComputeFlankTarget(NpcFollowCtrl *ctrl, s32 param_a, s32 param_b, VecFx32 *target_pos, VecFx32 *heading_vec, VecFx32 *flank_offset, s32 move_mode)
{
    VecFx32 delta_vec, actor_origin, goal_pos, rotated_off;
    s32 yaw_angle = FX_Atan2Idx(heading_vec->x, heading_vec->z);
    FieldActorSpatial *spatial = FieldActor_FindSpatial(ctrl->actor_id);
    u16 yaw_diff;

    if (spatial) {
        yaw_diff = yaw_angle - spatial->yaw;
        if (yaw_diff >= NPC_FOLLOW_REAR_ANGLE_MIN && yaw_diff <= NPC_FOLLOW_REAR_ANGLE_MAX) {
            vec3_copy(&actor_origin, &spatial->pos);
            VecFx32_Sub(&delta_vec, target_pos, &actor_origin);
            yaw_angle = FX_Atan2Idx(delta_vec.x, delta_vec.z);
        }
    }
    rotated_off = *flank_offset;
    VecFx32_RotateYaw(&rotated_off, yaw_angle);
    VecFx32_Add(&goal_pos, target_pos, &rotated_off);
    NpcFollowCtrl_SubmitMoveGoal(ctrl, param_a, param_b, &goal_pos, heading_vec, move_mode);
}
