// FUN_02097aa4 - readable. matched: src/arm9/FUN_02097aa4.c
/* Transition the NPC action controller into react state 10 when player actor flag bit 2 is set. */
#include <psz_net_ext.h>

s32 NpcActionCtrl_TryReactState(NpcActionCtrl *ctrl)
{
    if (NpcActorRef_HasPlayerFlagBit(ctrl->actor_ref, 2)) {
        ctrl->next_state = NPC_ACTION_STATE_REACT;
        ctrl->next_param = 0;
        NpcActionCtrl_ApplyTransition(ctrl);
        return 1;
    }
    return 0;
}
