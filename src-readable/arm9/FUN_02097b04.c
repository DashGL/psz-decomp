// FUN_02097b04 - readable. matched: src/arm9/FUN_02097b04.c
/* Decrement the action timer when the target is valid and report 1 once expired or invalid. */
#include <psz_net_ext.h>

s32 NpcActionCtrl_TickTimer(NpcActionCtrl *ctrl)
{
    if (!NpcActionTarget_IsInvalid(&ctrl->target)) {
        s32 remaining = ctrl->timer_ticks - 1;

        ctrl->timer_ticks = remaining;
        if (remaining <= 0)
            return 1;
        return 0;
    }
    return 1;
}
