// FUN_020df62c - readable. matched: src/arm9/FUN_020df62c.c
/* Abort any active DWC NetCheck HTTP and Auth work, wake its thread, and set error -7. */
#include "psz_upper_v5.h"

void DwcNetcheck_Abort(void)
{
    if (g_DwcNetcheckGlobals.ctrl) {
        if (g_DwcNetcheckGlobals.http)
            DwcHttp_AbortRequest(g_DwcNetcheckGlobals.http);
        DwcAuth_Abort();
        if (g_DwcNetcheckGlobals.ctrl->thread_active)
            Upper5_OsWakeupOrKillThread(g_DwcNetcheckGlobals.ctrl->thread_obj);
        g_DwcNetcheckGlobals.ctrl->result = DWC_NETCHECK_ERR_ABORTED;
    }
}
