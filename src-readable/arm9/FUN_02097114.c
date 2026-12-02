// FUN_02097114 - readable. matched: src/arm9/FUN_02097114.c
/* Return 1 when the NPC action target is valid and its countdown timer has expired. */
#include <psz_net_ext.h>

s32 NpcActionCtrl_IsTimerExpired(NpcActionCtrl *ctrl)
{
    if (NpcActionTarget_IsInvalid(&ctrl->target))
        return 0;
    if (ctrl->timer_ticks <= 0)
        return 1;
    return 0;
}
