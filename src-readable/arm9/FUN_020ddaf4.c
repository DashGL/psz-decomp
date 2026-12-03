// FUN_020ddaf4 - readable. matched: src/arm9/FUN_020ddaf4.c
/* Signal abort on the DWC auth worker, cancel any active HTTP request, and join the thread. */
#include "psz_upper_v8.h"

void DwcAuth_Abort(void)
{
    if (g_DwcAuthGlobalsSym.ctx) {
        Upper8_OsLockMutex(g_DwcAuthGlobalsSym.ctx->mutex);
        g_DwcAuthGlobalsSym.ctx->abort_flag = 1;
        Upper8_OsUnlockMutex(g_DwcAuthGlobalsSym.ctx->mutex);
        if (g_DwcAuthGlobalsSym.ctx->http_active)
            DwcHttp_Abort();
        if (g_DwcAuthGlobalsSym.ctx->thread_created)
            Upper8_OsJoinThread(g_DwcAuthGlobalsSym.ctx->thread_obj);
    }
}
