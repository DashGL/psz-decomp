// FUN_02097078 - readable. matched: src/arm9/FUN_02097078.c
/* Return 1 when the NPC action controller is currently in idle state 0, else 0. */
#include <psz_net_ext.h>

s32 NpcActionCtrl_IsIdle(NpcActionCtrl *ctrl)
{
    if (!ctrl->current_state)
        return 1;
    return 0;
}
