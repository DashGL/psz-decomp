// FUN_02070e50 - readable. matched: src/arm9/FUN_02070e50.c
/* Reset action FX controller flags and clear its associated channel and parameter state. */
#include <psz_gameplay_v3.h>

void ActionFxCtrl_Reset(ActionFxCtrl *ctrl)
{
    ctrl->active_flag = 0;
    ctrl->state_a = 0;
    ctrl->state_b = 0;
    ctrl->state_c = 0;
    ctrl->timer_flag = 0;
    Gp3_ActionFxResetChannel(ACTION_FX_RESET_CHANNEL, 0);
    Gp3_ActionFxResetParam(0);
}
