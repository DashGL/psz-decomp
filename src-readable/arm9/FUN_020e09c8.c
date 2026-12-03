// FUN_020e09c8 - readable. matched: src/arm9/FUN_020e09c8.c
/* Advance non-blocking WCM internet cleanup and return 1 once complete. */
#include "psz_upper_v6.h"

s32 DwcInet_CleanupAsync(void)
{
    DwcInetWork *inet_ctrl = g_DwcInetGlobalsAlt.ctrl;
    if (inet_ctrl == 0)
        return 1;
    {
        u16 cur_state = inet_ctrl->state;
        if (cur_state == DWC_INET_STATE_CLEANUP_WAIT)
            return 0;
        if (cur_state == DWC_INET_STATE_INIT) {
            g_DwcInetGlobalsAlt.ctrl = 0;
            return 1;
        }
    }
    inet_ctrl->state = DWC_INET_STATE_CLEANING;
    if (Upper6_Wcm_Cleanup()) {
        g_DwcInetGlobalsAlt.ctrl = 0;
        return 1;
    }
    return 0;
}
