// FUN_020970c4 - readable. matched: src/arm9/FUN_020970c4.c
/* Poll local party status and follow requirement to queue the next NPC action state. */
#include <psz_net_ext.h>

s32 NpcActionCtrl_PollPartyState(NpcActionCtrl *ctrl)
{
    if (PartyStatus_HasEffect(NPC_ACTION_STATE_FOLLOW, PartyMgr_GetLocalSlotIndex())) {
        ctrl->next_state = NPC_ACTION_STATE_PARTY_DOWN;
        ctrl->next_param = NPC_ACTION_TIMEOUT_60;
        NpcActionCtrl_SelectSlot(ctrl, ctrl->actor_ref->actor_slot);
        return 1;
    }
    if (NpcActionCtrl_NeedsFollow(ctrl)) {
        ctrl->next_state = NPC_ACTION_STATE_FOLLOW;
        ctrl->next_param = 0;
        NpcActionCtrl_SelectSlot(ctrl, PartyMgr_GetLocalSlotIndex());
        return 1;
    }
    return 0;
}
