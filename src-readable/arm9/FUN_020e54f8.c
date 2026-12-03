// FUN_020e54f8 - readable. matched: src/arm9/FUN_020e54f8.c
/* Tear down ServerBrowser, QR2, option buffers, and mark matchmaking cleaned up. */
#include "psz_upper_v6.h"

void DwcMatch_CleanupSession(void)
{
    if (Upper6_DwcMatch_GetCtrl() == 0)
        return;
    if (Upper6_DwcMatch_GetCtrl()->sb_handle) {
        if (g_DwcMatchGlobals.sb_in_callback == 0) {
            Upper6_Sb_Free(Upper6_DwcMatch_GetCtrl()->sb_handle);
            Upper6_DwcMatch_GetCtrl()->sb_handle = 0;
        } else
            g_DwcMatchGlobals.sb_free_pending = 1;
    }
    Upper6_DwcMatch_RequestClose();
    Upper6_DwcMatch_SetState(0);
    if (g_DwcMatchGlobals.opt_buf) {
        Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, g_DwcMatchGlobals.opt_buf, 0);
        g_DwcMatchGlobals.opt_buf = 0;
    }
    Upper6_DwcMatch_FreeAllOptKeys();
    Upper6_DwcMatch_GetCtrl()->cleanup_done_flag = 1;
}
