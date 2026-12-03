// FUN_02098b48 - readable. matched: src/arm9/FUN_02098b48.c
/* Face an NPC actor toward a target position and initiate left or right lateral strafe movement. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void NpcCmd_StrafeAroundTarget(NpcCmdHandle *cmd, VecFx32 *target_pos, s32 strafe_left)
{
    NpcCombatActor *npc_actor = UIV7_AS_PTR(NpcCombatActor, FieldActor_FindById(cmd->actor_id));

    if (npc_actor && !NpcActor_IsDisabled(npc_actor) && npc_actor->is_action_ready()) {
        VecFx32 diff_vec;
        VecFx32 src_pos;
        s32 aim_yaw;

        UiV7_Vec3Copy(&src_pos, &npc_actor->position);
        Vec3_SubRaw(&diff_vec, target_pos, &src_pos);
        aim_yaw = Math_Atan2Fx(diff_vec.x, diff_vec.z);
        npc_actor->facing_yaw = aim_yaw;
        if (strafe_left) {
            npc_actor->move_yaw = aim_yaw + NPC_STRAFE_ANGLE_OFFSET;
            cmd->cmd_state = NPC_CMD_STATE_STRAFE_LEFT;
        } else {
            npc_actor->move_yaw = aim_yaw - NPC_STRAFE_ANGLE_OFFSET;
            cmd->cmd_state = NPC_CMD_STATE_STRAFE_RIGHT;
        }
        NpcActor_BeginStrafe(npc_actor, NPC_STRAFE_MOVE_MODE, target_pos);
    }
}

#ifdef __cplusplus
}
#endif
