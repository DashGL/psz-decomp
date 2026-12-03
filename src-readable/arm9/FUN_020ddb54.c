// FUN_020ddb54 - readable. matched: src/arm9/FUN_020ddb54.c
/* Tear down any active HTTP context, free the DWC Auth work block, and clear its global slot. */
#include "psz_upper_v5.h"

void DwcAuth_Destroy(void)
{
    DwcAuthWork *auth_work = g_DwcAuthPtrs[2];
    if (auth_work) {
        void (*free_cb)(const char *, void *, u32) = auth_work->free_fn;
        void *http_ctx = auth_work->http_ctx;
        if (http_ctx)
            DwcHttp_Destroy(http_ctx);
        free_cb(g_DwcAuthFreeTag, g_DwcAuthPtrs[2], 0);
        g_DwcAuthPtrs[2] = 0;
    }
}
