// FUN_02097960 - readable. matched: src/arm9/FUN_02097960.c
/* Queue a validated NPC action request when unlocked, latch the action-lock flag, and notify AI. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_QueueAction(NpcActionCtrl *ctrl, s32 action_idx, s32 req_arg_a, u32 req_arg_b)
{
    if (!(ctrl->ctrl_flags & NPC_CTRL_FLAG_ACTION_LOCK) && action_idx >= 0 && action_idx < NPC_ACTION_MAX_INDEX) {
        ctrl->request.active = 1;
        ctrl->request.action_idx = action_idx;
        ctrl->request.arg_a = req_arg_a;
        ctrl->request.arg_b = req_arg_b;
        ctrl->ctrl_flags |= NPC_CTRL_FLAG_ACTION_LOCK;
        NpcAiMgr_NotifyActionQueued(ctrl->ai_mgr, ctrl->slot_id, action_idx);
        return 1;
    }
    return 0;
}
