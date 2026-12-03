// FUN_020df594 - readable. matched: src/arm9/FUN_020df594.c
/* Destroy the DWC NetCheck HTTP and auth contexts and release all allocated NetCheck work buffers. */
#include "psz_upper_v9.h"

void DwcNetCheck_Finish(void)
{
    DwcMemFreeFn deallocator = g_DwcNetCheckGlobal.work->cfg.free_fn;
    if (g_DwcNetCheckGlobal.http) {
        DwcHttp_Destroy(g_DwcNetCheckGlobal.http);
        deallocator(g_DwcNetCheckHttpFreeTag, g_DwcNetCheckGlobal.http, 0);
        g_DwcNetCheckGlobal.http = 0;
    }
    DwcAuth_Destroy();
    if (g_DwcNetCheckGlobal.work) {
        if (g_DwcNetCheckGlobal.work->buf1) {
            deallocator(g_DwcNetCheckBuf1FreeTag, g_DwcNetCheckGlobal.work->buf1, 0);
            g_DwcNetCheckGlobal.work->buf1 = 0;
        }
        if (g_DwcNetCheckGlobal.work->buf2) {
            deallocator(g_DwcNetCheckBuf2FreeTag, g_DwcNetCheckGlobal.work->buf2, 0);
            g_DwcNetCheckGlobal.work->buf2 = 0;
        }
        deallocator(g_DwcNetCheckWorkFreeTag, g_DwcNetCheckGlobal.work, 0);
        g_DwcNetCheckGlobal.work = 0;
    }
}
