// FUN_020e098c - readable. matched: src/arm9/FUN_020e098c.c
/* Synchronously tear down WCM internet state and clear the global inet pointer. */
#include "psz_upper_v6.h"

void DwcInet_Cleanup(void)
{
    DwcInetWork *inet_ctrl = g_DwcInetGlobalsAlt.ctrl;
    if (inet_ctrl) {
        if (inet_ctrl->state == DWC_INET_STATE_INIT) {
            g_DwcInetGlobalsAlt.ctrl = 0;
            return;
        }
        while (Upper6_Wcm_Cleanup() == 0)
            Upper6_OsSleepMs(DWC_INET_CLEANUP_SLEEP_MS);
        g_DwcInetGlobalsAlt.ctrl = 0;
    }
}
