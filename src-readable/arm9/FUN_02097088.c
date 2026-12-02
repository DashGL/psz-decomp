// FUN_02097088 - readable. matched: src/arm9/FUN_02097088.c
/* Exit the current NPC state box, switch to the queued next state, and invoke its enter handler. */
#include <psz_net_ext.h>

void NpcActionCtrl_ApplyTransition(NpcActionCtrl *ctrl)
{
    NpcActionStateBox *state_box = ctrl->state_box;

    if (state_box) {
        s32 param_val;
        s32 prev_state = state_box->state_id;

        param_val = ctrl->next_param;

        NpcState_Exit(state_box, ctrl->next_state);
        state_box = ctrl->state_box;
        state_box->state_id = ctrl->next_state;
        if (state_box->state_id != NPC_ACTION_STATE_SPECIAL_A
            && state_box->state_id != NPC_ACTION_STATE_SPECIAL_B)
            state_box->dirty_flag = 1;
        ctrl->current_state = ctrl->next_state;
        ctrl->next_state = 0;
        ctrl->next_param = 0;
        NpcState_Enter(ctrl->state_box, prev_state, param_val);
    }
}
