// FUN_020e2b84 - readable. matched: src/arm9/FUN_020e2b84.c
/* Poll GP every 300ms during friend synchronization and return the GP result. */
#include "psz_upper_v6.h"

s32 DwcFriend_PollGpPeriodic(void)
{
    s32 gp_status = 0;
    DwcFriendWork *friend_ctrl = g_DwcFriendGlobalsAlt.ctrl;
    if (UPPER6_TICKS_TO_MS(Upper6_OsGetTick() - friend_ctrl->last_poll_tick) >= DWC_FRIEND_POLL_INTERVAL_MS) {
        friend_ctrl->poll_count++;
        gp_status = Upper6_Gp_Process(g_DwcFriendGlobalsAlt.ctrl->gp_conn);
        g_DwcFriendGlobalsAlt.ctrl->last_poll_tick = Upper6_OsGetTick();
    }
    return gp_status;
}
