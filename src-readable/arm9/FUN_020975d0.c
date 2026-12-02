// FUN_020975d0 - readable. matched: src/arm9/FUN_020975d0.c
/* Verify the NPC's current target is valid, active, and distinct from self before checking action. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_CanTargetAction(NpcActionCtrl *ctrl, s32 check_a, s32 check_b)
{
    if (ctrl->target_id == NPC_TARGET_NONE)
        return 0;
    if (NpcTarget_IsPlayerActor(ctrl->target_id) && !NpcTarget_IsActive(ctrl->target_id))
        return 0;
    if (ctrl->target_id == ctrl->owner_ref->actor_id)
        return 0;
    return NpcAiMgr_CheckActionTarget(ctrl->ai_mgr, ctrl->slot_id, ctrl->goal_pos, check_a, check_b);
}
